#include "quotes/quotes.hpp"

#include <random>
#include <chrono>
#include <thread>
#include <iostream>

namespace breathe::quotes {

namespace {

const std::vector<std::string>& get_builtin_quotes() {
    static const std::vector<std::string> quotes = {
        "🧘 Take a breath. This moment is all there is.",
        "🌱 What you resist persists. What you accept transforms.",
        "⭐ The present moment is the only time over which we have dominion. - Thich Nhat Hanh",
        "🍃 Wherever you are, be there totally. - Eckhart Tolle",
        "🌊 You have power over your mind—not outside events. Realize this, and you will find strength. - Marcus Aurelius",
        "🎯 The best way to take care of the future is to take care of the present moment.",
        "🌸 Peace comes from within. Do not seek it without. - Buddha",
        "🕯️ Between stimulus and response there is a space. In that space is our power to choose our response.",
        "🌿 Mindfulness is about being fully awake in our lives.",
        "⚡ This too shall pass. Notice what arises, and let it go.",
        "🎋 The mind is everything. What you think you become. - Buddha",
        "🌅 Each morning we are born again. What we do today is what matters most.",
        "🪨 Be like water making its way through cracks. - Bruce Lee",
        "🌊 Flow with whatever may happen and let your mind be free.",
        "⭐ The quieter you become, the more you are able to hear.",
        "🌱 In the beginner's mind there are many possibilities, in the expert's mind there are few. - Shunryu Suzuki",
        "🕊️ Let go or be dragged. - Zen Proverb",
        "🌸 The only way out is through.",
        "🎯 Focus on the step in front of you, not the whole staircase.",
        "🌿 Breathe in calm, breathe out chaos.",
        "⚖️ Balance is not something you find, it's something you create.",
        "🌊 When you realize nothing is lacking, the whole world belongs to you. - Lao Tzu",
        "🪷 Muddy water is best cleared by leaving it alone. - Alan Watts",
        "🌅 Every moment is a fresh beginning. - T.S. Eliot",
        "🎋 Simplicity is the ultimate sophistication."
    };
    return quotes;
}

} // anonymous namespace

QuoteService::QuoteService() : quotes_(get_builtin_quotes()) {}

std::string QuoteService::get_random_quote() const {
    if (quotes_.empty()) {
        return "";
    }
    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<size_t> dist(0, quotes_.size() - 1);
    
    return quotes_[dist(gen)];
}

std::vector<std::string> QuoteService::get_all_quotes() const {
    return quotes_;
}

size_t QuoteService::quote_count() const {
    return quotes_.size();
}

std::pair<std::string, std::string> parse_quote_emoji(const std::string& quote) {
    if (quote.empty()) {
        return {"💭", ""};
    }
    
    // UTF-8 表情符号通常以特定字节开头
    // 检查是否以表情符号开头（4字节 UTF-8 序列）
    size_t pos = 0;
    
    // 跳过表情符号（可能是多字节）
    if (!quote.empty()) {
        unsigned char first = static_cast<unsigned char>(quote[0]);
        
        // 4字节 UTF-8 (表情符号)
        if ((first & 0xF0) == 0xF0 && quote.size() >= 4) {
            pos = 4;
        }
        // 3字节 UTF-8
        else if ((first & 0xE0) == 0xE0 && quote.size() >= 3) {
            pos = 3;
        }
        // 2字节 UTF-8
        else if ((first & 0xC0) == 0xC0 && quote.size() >= 2) {
            pos = 2;
        }
        // ASCII
        else if (first < 0x80) {
            return {"💭", quote};
        }
    }
    
    // 跳过表情符号后可能的变体选择器 (0xEF 0xB8 0x8F = ️)
    if (pos < quote.size() && quote.size() >= pos + 3) {
        unsigned char b1 = static_cast<unsigned char>(quote[pos]);
        unsigned char b2 = static_cast<unsigned char>(quote[pos + 1]);
        unsigned char b3 = static_cast<unsigned char>(quote[pos + 2]);
        if (b1 == 0xEF && b2 == 0xB8 && b3 == 0x8F) {
            pos += 3;
        }
    }
    
    if (pos == 0) {
        return {"💭", quote};
    }
    
    std::string emoji = quote.substr(0, pos);
    std::string text = quote.substr(pos);
    
    // 去除文本开头的空格
    size_t text_start = text.find_first_not_of(' ');
    if (text_start != std::string::npos) {
        text = text.substr(text_start);
    }
    
    return {emoji, text};
}

std::vector<std::string> wrap_text(const std::string& text, int max_width) {
    std::vector<std::string> lines;
    if (text.empty() || max_width <= 0) {
        return lines;
    }
    
    std::string current_line;
    std::string word;
    
    for (size_t i = 0; i <= text.size(); ++i) {
        char c = (i < text.size()) ? text[i] : ' ';
        
        if (c == ' ' || c == '\n' || i == text.size()) {
            if (!word.empty()) {
                if (current_line.empty()) {
                    current_line = word;
                } else if (static_cast<int>(current_line.size() + 1 + word.size()) <= max_width) {
                    current_line += " " + word;
                } else {
                    lines.push_back(current_line);
                    current_line = word;
                }
                word.clear();
            }
            
            if (c == '\n' && !current_line.empty()) {
                lines.push_back(current_line);
                current_line.clear();
            }
        } else {
            word += c;
        }
    }
    
    if (!current_line.empty()) {
        lines.push_back(current_line);
    }
    
    return lines;
}

void display_beautifully(const std::string& quote) {
    auto [emoji, text] = parse_quote_emoji(quote);
    auto lines = wrap_text(text, 50);
    
    const std::string padding = "    ";
    
    std::cout << "\n";
    std::cout << padding << emoji << " ";
    
    for (size_t i = 0; i < lines.size(); ++i) {
        if (i > 0) {
            std::cout << padding << "  ";
        }
        
        for (char c : lines[i]) {
            std::cout << c << std::flush;
            std::this_thread::sleep_for(std::chrono::milliseconds(30));
        }
        std::cout << "\n";
    }
    
    std::cout << "\n";
}

} // namespace breathe::quotes
