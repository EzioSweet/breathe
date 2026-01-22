#include "reflection/reflection.hpp"
#include "terminal/terminal.hpp"

#include <iostream>
#include <thread>
#include <chrono>

namespace breathe::reflection {

namespace {

const std::string PADDING = "    ";

void print_with_delay(const std::string& text, int delay_seconds) {
    std::cout << text << std::flush;
    std::this_thread::sleep_for(std::chrono::seconds(delay_seconds));
}

} // anonymous namespace

PromptSet get_default_prompts() {
    // 需求 5.1, 5.2, 5.3, 5.4: 定义默认反思提示数据
    PromptSet prompts;
    prompts.title = "🕯️  Evening Reflection";
    prompts.instructions = {
        "Close your eyes for a moment...",
        "Take three deep breaths..."
    };
    prompts.prompt_title = "📝 Gentle reflection:";
    prompts.prompts = {
        "• What thoughts kept pulling you away today?",
        "• Were there moments when you were truly present?",
        "• What patterns do you notice in your mind?"
    };
    prompts.closing = {
        "These are just thoughts. They come and go like clouds.",
        "The noticing itself is the practice. 🙏"
    };
    return prompts;
}

void run_reflection() {
    // 需求 5.1: 显示标题和初始引导语
    terminal::CursorHider cursor_hider;
    
    terminal::setup_signal_handler([]() {
        terminal::show_cursor();
    });
    
    auto prompts = get_default_prompts();
    
    // 需求 5.1: 显示标题
    std::cout << "\n";
    std::cout << PADDING << prompts.title << "\n\n";
    
    // 需求 5.5: 适当的时间间隔（1-5秒）
    std::this_thread::sleep_for(std::chrono::seconds(2));
    
    // 需求 5.2: 引导用户闭眼并进行三次深呼吸
    for (const auto& instruction : prompts.instructions) {
        print_with_delay(PADDING + instruction + "\n", 3);
    }
    
    std::cout << "\n";
    // 需求 5.5: 适当的时间间隔
    std::this_thread::sleep_for(std::chrono::seconds(5));
    
    // 需求 5.3: 依次显示反思提示问题
    std::cout << PADDING << prompts.prompt_title << "\n\n";
    std::this_thread::sleep_for(std::chrono::seconds(2));
    
    // 需求 5.3: 每个问题间隔 8 秒
    for (const auto& prompt : prompts.prompts) {
        print_with_delay(PADDING + "   " + prompt + "\n", 8);
    }
    
    std::cout << "\n";
    // 需求 5.5: 适当的时间间隔
    std::this_thread::sleep_for(std::chrono::seconds(3));
    
    // 需求 5.4: 显示结束语和鼓励信息
    for (const auto& closing : prompts.closing) {
        print_with_delay(PADDING + closing + "\n", 2);
    }
    
    std::cout << "\n";
}

} // namespace breathe::reflection
