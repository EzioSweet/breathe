// 名言服务测试
// Feature: breathe, Property 3: 名言随机选择有效性
// Feature: breathe, Property 4: 表情符号解析正确性
// Feature: breathe, Property 5: 文本换行正确性

#include <boost/ut.hpp>
#include <algorithm>
#include <set>
#include <random>
#include "quotes/quotes.hpp"

using namespace boost::ut;
using namespace breathe::quotes;

// ============================================================================
// Property 3: 名言随机选择有效性
// **验证: 需求 4.2**
// ============================================================================
static suite<"Property 3: 名言随机选择有效性"> property_3 = [] {
    "get_random_quote returns valid quote from list"_test = [] {
        QuoteService service;
        expect(service.quote_count() >= 25u) << "should have at least 25 quotes";
        
        auto all_quotes = service.get_all_quotes();
        expect(!all_quotes.empty()) << "all_quotes should not be empty";
        
        std::set<std::string> quote_set(all_quotes.begin(), all_quotes.end());
        
        // 多次调用确保随机性被测试
        for (int i = 0; i < 100; ++i) {
            std::string quote = service.get_random_quote();
            expect(!quote.empty()) << "quote should not be empty";
            expect(quote_set.count(quote) == 1u) << "quote should be in the list";
        }
    };
};

// ============================================================================
// Property 4: 表情符号解析正确性
// **验证: 需求 4.4**
// ============================================================================
static suite<"Property 4: 表情符号解析正确性"> property_4 = [] {
    "parse_quote_emoji separates emoji from text for builtin quotes"_test = [] {
        QuoteService service;
        auto all_quotes = service.get_all_quotes();
        expect(!all_quotes.empty());
        
        for (const auto& quote : all_quotes) {
            auto [emoji, text] = parse_quote_emoji(quote);
            expect(!emoji.empty()) << "emoji should not be empty for: " << quote;
            expect(!text.empty()) << "text should not be empty for: " << quote;
        }
    };
    
    "parse_quote_emoji returns default emoji for plain ASCII text"_test = [] {
        std::vector<std::string> plain_texts = {
            "Hello world",
            "This is a test",
            "No emoji here",
            "Just plain text"
        };
        
        for (const auto& text : plain_texts) {
            auto [emoji, parsed_text] = parse_quote_emoji(text);
            expect(emoji == "💭") << "should return default emoji for: " << text;
        }
    };
    
    "parse_quote_emoji handles empty string"_test = [] {
        auto [emoji, text] = parse_quote_emoji("");
        expect(emoji == "💭") << "should return default emoji for empty string";
        expect(text.empty()) << "text should be empty";
    };
    
    "parse_quote_emoji correctly parses known emoji quotes"_test = [] {
        auto [emoji1, text1] = parse_quote_emoji("🧘 Take a breath.");
        expect(!emoji1.empty()) << "emoji should be extracted";
        expect(text1 == "Take a breath.") << "text should be: Take a breath.";
        
        auto [emoji2, text2] = parse_quote_emoji("🌱 Grow.");
        expect(!emoji2.empty()) << "emoji should be extracted";
        expect(text2 == "Grow.") << "text should be: Grow.";
    };
};

// ============================================================================
// Property 5: 文本换行正确性
// **验证: 需求 4.5**
// ============================================================================
static suite<"Property 5: 文本换行正确性"> property_5 = [] {
    "wrap_text lines do not exceed max_width"_test = [] {
        std::string text = "This is a test string that should be wrapped properly across multiple lines";
        int max_width = 20;
        auto lines = wrap_text(text, max_width);
        
        expect(!lines.empty()) << "should produce lines";
        
        for (const auto& line : lines) {
            // 如果行超过最大宽度，它必须是单个单词
            if (static_cast<int>(line.size()) > max_width) {
                expect(line.find(' ') == std::string::npos) 
                    << "long line should be single word: " << line;
            }
        }
    };
    
    "wrap_text preserves all words"_test = [] {
        std::string text = "one two three four five";
        auto lines = wrap_text(text, 10);
        
        // 重新组合所有行
        std::string combined;
        for (size_t i = 0; i < lines.size(); ++i) {
            if (i > 0) combined += " ";
            combined += lines[i];
        }
        
        expect(combined == text) << "all words should be preserved";
    };
    
    "wrap_text handles empty input"_test = [] {
        auto lines = wrap_text("", 50);
        expect(lines.empty()) << "empty input should return empty result";
    };
    
    "wrap_text handles zero width"_test = [] {
        auto lines = wrap_text("test", 0);
        expect(lines.empty()) << "zero width should return empty result";
    };
    
    "wrap_text handles negative width"_test = [] {
        auto lines = wrap_text("test", -1);
        expect(lines.empty()) << "negative width should return empty result";
    };
    
    "wrap_text handles single long word"_test = [] {
        std::string long_word = "supercalifragilisticexpialidocious";
        auto lines = wrap_text(long_word, 10);
        expect(lines.size() == 1u) << "single word should be one line";
        expect(lines[0] == long_word) << "word should be preserved";
    };
    
    "wrap_text with various widths"_test = [] {
        std::string text = "The quick brown fox jumps over the lazy dog";
        
        for (int width = 10; width <= 50; width += 10) {
            auto lines = wrap_text(text, width);
            expect(!lines.empty()) << "should produce lines for width " << width;
            
            // 验证每行不超过宽度（除非是单个长单词）
            for (const auto& line : lines) {
                if (static_cast<int>(line.size()) > width) {
                    expect(line.find(' ') == std::string::npos);
                }
            }
        }
    };
};
