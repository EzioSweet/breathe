#include "breathing/session.hpp"
#include "terminal/terminal.hpp"
#include "quotes/quotes.hpp"

#include <iostream>
#include <thread>
#include <chrono>

namespace breathe::breathing {

namespace {

const std::string PADDING = "    ";
const int CENTER_ROW_OFFSET = 5;
const int CENTER_COL = 29; // LeftPadding + 25

// 简单动画图案
const std::vector<std::string> INHALE_PATTERNS = {
    "·", "○", "○○", "●○○", "●●○○", "●●●○", "●●●●"
};

const std::vector<std::string> HOLD_PATTERNS = {
    "●●●●", "●●●●", "●●●●", "●●●●"
};

const std::vector<std::string> EXHALE_PATTERNS = {
    "●●●●", "●●●○", "●●○○", "●○○○", "○○○○", "○○  ", "○   "
};

const std::vector<std::string> REST_PATTERNS = {
    "·", "·", "·", "·"
};

// Helper function to draw at a position relative to current cursor
void draw_at_position_relative(int row_offset, int col, const std::string& ch) {
    terminal::save_cursor();
    
    if (row_offset > 0) {
        terminal::move_down(row_offset);
    } else if (row_offset < 0) {
        terminal::move_up(-row_offset);
    }
    
    terminal::move_to_column(col);
    std::cout << ch;
    
    terminal::restore_cursor();
}

// Clear the breathing circle area
void clear_circle_area_relative(int row_offset, int /* center_col */) {
    terminal::save_cursor();
    for (int row = row_offset - 4; row <= row_offset + 4; ++row) {
        if (row > 0) {
            terminal::move_down(row);
        } else if (row < 0) {
            terminal::move_up(-row);
        }
        terminal::move_to_column(1);
        std::cout << std::string(80, ' ');
        terminal::restore_cursor();
        terminal::save_cursor();
    }
    terminal::restore_cursor();
}

// Draw a breathing circle at relative position
void draw_breathing_circle_relative(int row_offset, int center_col, int size, const std::string& ch) {
    if (size <= 1) {
        draw_at_position_relative(row_offset, center_col, ch);
        return;
    }
    
    // Draw concentric circles for larger sizes
    for (int radius = 1; radius <= size; ++radius) {
        // Calculate positions for circle points
        std::vector<std::pair<int, int>> points = {
            {row_offset - radius, center_col},       // top
            {row_offset + radius, center_col},       // bottom
            {row_offset, center_col - radius * 2},   // left (wider for terminal)
            {row_offset, center_col + radius * 2}    // right
        };
        
        // Add diagonal points for larger circles
        if (radius > 1) {
            int diag = static_cast<int>(radius * 0.7);
            points.push_back({row_offset - diag, center_col - diag});
            points.push_back({row_offset - diag, center_col + diag});
            points.push_back({row_offset + diag, center_col - diag});
            points.push_back({row_offset + diag, center_col + diag});
        }
        
        std::string circle_char = (radius < size) ? "·" : ch;
        
        for (const auto& point : points) {
            draw_at_position_relative(point.first, point.second, circle_char);
        }
    }
}

} // anonymous namespace

Session::Session(const SessionConfig& config) : config_(config) {}

void Session::start() {
    terminal::CursorHider cursor_hider;
    
    terminal::setup_signal_handler([]() {
        terminal::show_cursor();
    });
    
    // 检测 Apple Terminal，自动使用简单模式
    if (terminal::is_apple_terminal()) {
        config_.simple_mode = true;
    }
    
    if (config_.simple_mode) {
        run_simple_session();
    } else {
        run_complex_session();
    }
    
    if (config_.show_quote) {
        quotes::QuoteService service;
        quotes::display_beautifully(service.get_random_quote());
    }
}

void Session::start_anchor() {
    if (!terminal::supports_raw_mode()) {
        std::cerr << PADDING << "Error: Terminal does not support raw mode.\n";
        std::cerr << PADDING << "Try using 'breathe now' instead.\n";
        return;
    }
    
    terminal::CursorHider cursor_hider;
    terminal::RawMode raw_mode;
    
    if (!raw_mode.is_valid()) {
        std::cerr << PADDING << "Error: Could not enter raw mode.\n";
        std::cerr << PADDING << "Try using 'breathe now' instead.\n";
        return;
    }
    
    terminal::setup_signal_handler([]() {
        terminal::show_cursor();
    });
    
    run_anchor_loop();
}

bool Session::should_show_quote() const {
    return config_.show_quote;
}

void Session::run_simple_session() {
    print_with_padding("🧘 Starting breathing session...\n");
    add_section_spacing();
    
    for (int cycle = 0; cycle < config_.cycles; ++cycle) {
        if (cycle > 0) {
            print_with_padding("...\n");
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
        
        draw_simple_phase("😮‍💨", "Breathe in...", config_.inhale_duration, INHALE_PATTERNS);
        draw_simple_phase("😶", "Hold...", config_.hold_duration, HOLD_PATTERNS);
        draw_simple_phase("😌", "Breathe out...", config_.exhale_duration, EXHALE_PATTERNS);
        draw_simple_phase("🙂", "Rest...", config_.rest_duration, REST_PATTERNS);
    }
    
    add_section_spacing();
    print_with_padding("✨ Session complete.\n");
}

void Session::run_complex_session() {
    print_with_padding("   Let's breathe 🌸\n");
    add_section_spacing();
    
    // Reserve dedicated space for breathing visualization (12 lines)
    std::cout << "\n"; // Guidance text line
    for (int i = 0; i < 10; ++i) {
        std::cout << "\n"; // Circle area
    }
    std::cout << "\n"; // Bottom buffer
    
    // Move cursor back to start of breathing area
    terminal::move_up(12);
    
    // Breathing phases
    struct PhaseInfo {
        std::string name;
        std::string emoji;
        int duration;
        std::string instruction;
        std::string breath_type;
    };
    
    std::vector<PhaseInfo> phases = {
        {"inhale", "🌬️", config_.inhale_duration, "Breathe in gently, let your body expand...", "expand"},
        {"hold", "✨", config_.hold_duration, "Hold softly, feel the fullness...", "full"},
        {"exhale", "🌸", config_.exhale_duration, "Release slowly, let everything go...", "contract"},
        {"rest", "🕯️", config_.rest_duration, "Rest in the emptiness, be present...", "empty"}
    };
    
    for (int cycle = 0; cycle < config_.cycles; ++cycle) {
        for (const auto& phase : phases) {
            // Show gentle guidance for each phase
            show_breathing_guidance(phase.emoji, phase.name, phase.instruction);
            
            // Animate the breathing circle for this phase
            animate_breathing_circle(phase.breath_type, phase.duration);
        }
        
        // Brief pause between breathing cycles
        if (cycle < config_.cycles - 1) {
            show_breathing_guidance("💫", "rest", "Feel the rhythm... continuing...");
            std::this_thread::sleep_for(std::chrono::seconds(2));
        }
    }
    
    // Move cursor to end of breathing area
    terminal::move_down(12);
    
    clear_breathing_display();
    add_section_spacing();
    print_with_padding("   🙏 Complete\n");
}

void Session::draw_simple_phase(const std::string& emoji, 
                                 const std::string& instruction,
                                 int duration,
                                 const std::vector<std::string>& patterns) {
    int steps = static_cast<int>(patterns.size());
    int delay_ms = (duration * 1000) / steps;
    
    for (int i = 0; i < steps; ++i) {
        terminal::clear_line();
        terminal::move_to_column(1);
        std::cout << PADDING << emoji << " " << instruction << " " << patterns[i] << std::flush;
        std::this_thread::sleep_for(std::chrono::milliseconds(delay_ms));
    }
    std::cout << "\n";
}

void Session::run_anchor_loop() {
    print_with_padding("🎯 Anchor Mode\n");
    print_with_padding("Press SPACE to toggle inhale/exhale, 'q' to quit\n");
    add_section_spacing();
    
    const int max_size = 10;
    int size = 0;
    std::string phase = "paused";
    
    print_with_padding("Press SPACE to begin...\n");
    
    while (true) {
        int ch = terminal::read_char_nonblocking();
        
        if (ch == 'q' || ch == 'Q' || ch == 3) { // 'q', 'Q', or Ctrl+C
            break;
        }
        
        if (ch == ' ') {
            if (phase == "paused") {
                phase = "inhale";
            } else if (phase == "inhale") {
                phase = "exhale";
            }
        }
        
        // 更新大小
        if (phase == "inhale" && size < max_size) {
            size++;
        } else if (phase == "exhale" && size > 0) {
            size--;
        } else if (phase == "exhale" && size == 0) {
            phase = "paused";
        }
        
        draw_anchor_visual(size, max_size, phase);
        
        std::this_thread::sleep_for(std::chrono::milliseconds(90));
    }
    
    add_section_spacing();
    print_with_padding("✨ Anchor session complete.\n");
}

void Session::draw_anchor_visual(int size, int max_size, const std::string& phase) {
    terminal::clear_line();
    terminal::move_to_column(1);
    
    std::string visual;
    for (int i = 0; i < size; ++i) {
        visual += "●";
    }
    for (int i = size; i < max_size; ++i) {
        visual += "○";
    }
    
    std::string phase_text;
    if (phase == "inhale") {
        phase_text = "😮‍💨 Inhale...";
    } else if (phase == "exhale") {
        phase_text = "😌 Exhale...";
    } else {
        phase_text = "🙂 Ready...";
    }
    
    std::cout << PADDING << phase_text << " [" << visual << "]" << std::flush;
}

void Session::show_breathing_guidance(const std::string& emoji, const std::string& /* phase */, const std::string& instruction) {
    terminal::save_cursor();
    terminal::move_to_column(1);
    std::cout << PADDING << "   " << emoji << " " << instruction << std::string(20, ' ');
    terminal::restore_cursor();
}

void Session::animate_breathing_circle(const std::string& breath_type, int duration) {
    for (int second = 1; second <= duration; ++second) {
        int circle_size;
        std::string circle_char;
        
        if (breath_type == "expand") {
            double progress = static_cast<double>(second) / duration;
            circle_size = 1 + static_cast<int>(progress * 3);
            circle_char = "○";
        } else if (breath_type == "full") {
            circle_size = 4;
            circle_char = "●";
        } else if (breath_type == "contract") {
            double progress = static_cast<double>(second) / duration;
            circle_size = 4 - static_cast<int>(progress * 3);
            circle_char = "○";
        } else { // empty
            circle_size = 1;
            circle_char = "·";
        }
        
        clear_circle_area_relative(CENTER_ROW_OFFSET, CENTER_COL);
        draw_breathing_circle_relative(CENTER_ROW_OFFSET, CENTER_COL, circle_size, circle_char);
        
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}

void Session::clear_breathing_display() {
    terminal::save_cursor();
    terminal::move_to_column(1);
    std::cout << std::string(80, ' ');
    terminal::restore_cursor();
}

void print_with_padding(const std::string& text) {
    std::cout << PADDING << text;
}

void add_section_spacing() {
    std::cout << "\n";
}

void add_bottom_padding() {
    std::cout << "\n\n";
}

AnchorTransitionResult compute_anchor_transition(
    AnchorState current_state,
    int current_size,
    int max_size,
    int input_char
) {
    AnchorTransitionResult result;
    result.new_state = current_state;
    result.new_size = current_size;
    result.should_exit = false;
    
    // 检查退出条件
    if (input_char == 'q' || input_char == 'Q' || input_char == 3) {
        result.should_exit = true;
        return result;
    }
    
    // 处理空格输入
    if (input_char == ' ') {
        if (current_state == AnchorState::Paused) {
            result.new_state = AnchorState::Inhale;
        } else if (current_state == AnchorState::Inhale) {
            result.new_state = AnchorState::Exhale;
        }
        // 在 Exhale 状态按空格不改变状态
    }
    
    // 更新大小
    if (result.new_state == AnchorState::Inhale && result.new_size < max_size) {
        result.new_size++;
    } else if (result.new_state == AnchorState::Exhale) {
        if (result.new_size > 0) {
            result.new_size--;
        } else {
            result.new_state = AnchorState::Paused;
        }
    }
    
    return result;
}

} // namespace breathe::breathing
