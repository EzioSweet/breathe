// 呼吸会话测试
// Feature: breathe, Property 2: 锚定模式状态转换正确性
// Feature: breathe, Property 6: 输出左边距一致性

#include <boost/ut.hpp>
#include <sstream>
#include <iostream>
#include "breathing/session.hpp"

using namespace boost::ut;
using namespace breathe::breathing;

// ============================================================================
// Property 2: 锚定模式状态转换正确性
// **验证: 需求 3.2, 3.3, 3.6**
// ============================================================================
static suite<"Property 2: 锚定模式状态转换正确性"> property_2 = [] {
    "space in paused state transitions to inhale"_test = [] {
        auto result = compute_anchor_transition(AnchorState::Paused, 0, 10, ' ');
        expect(result.new_state == AnchorState::Inhale) << "should transition to inhale";
        expect(!result.should_exit) << "should not exit";
    };
    
    "space in inhale state transitions to exhale"_test = [] {
        auto result = compute_anchor_transition(AnchorState::Inhale, 5, 10, ' ');
        expect(result.new_state == AnchorState::Exhale) << "should transition to exhale";
        expect(!result.should_exit) << "should not exit";
    };
    
    "exhale with size 0 transitions to paused"_test = [] {
        // 当 size 为 0 且状态为 exhale 时，应该转换到 paused
        auto result = compute_anchor_transition(AnchorState::Exhale, 0, 10, -1);
        expect(result.new_state == AnchorState::Paused) << "should transition to paused";
        expect(result.new_size == 0) << "size should remain 0";
        expect(!result.should_exit) << "should not exit";
    };
    
    "exhale with size > 0 stays in exhale and decrements"_test = [] {
        auto result = compute_anchor_transition(AnchorState::Exhale, 5, 10, -1);
        expect(result.new_state == AnchorState::Exhale) << "should stay in exhale";
        expect(result.new_size == 4) << "size should decrement";
        expect(!result.should_exit) << "should not exit";
    };
    
    "q key causes exit"_test = [] {
        auto result = compute_anchor_transition(AnchorState::Inhale, 5, 10, 'q');
        expect(result.should_exit) << "should exit on 'q'";
    };
    
    "Q key causes exit"_test = [] {
        auto result = compute_anchor_transition(AnchorState::Exhale, 3, 10, 'Q');
        expect(result.should_exit) << "should exit on 'Q'";
    };
    
    "Ctrl+C (char 3) causes exit"_test = [] {
        auto result = compute_anchor_transition(AnchorState::Paused, 0, 10, 3);
        expect(result.should_exit) << "should exit on Ctrl+C";
    };
    
    "inhale increments size up to max"_test = [] {
        // 测试 inhale 状态下 size 递增
        auto result = compute_anchor_transition(AnchorState::Inhale, 5, 10, -1);
        expect(result.new_state == AnchorState::Inhale) << "should stay in inhale";
        expect(result.new_size == 6) << "size should increment";
    };
    
    "inhale does not exceed max_size"_test = [] {
        auto result = compute_anchor_transition(AnchorState::Inhale, 10, 10, -1);
        expect(result.new_state == AnchorState::Inhale) << "should stay in inhale";
        expect(result.new_size == 10) << "size should not exceed max";
    };
    
    "paused state does not change size"_test = [] {
        auto result = compute_anchor_transition(AnchorState::Paused, 0, 10, -1);
        expect(result.new_state == AnchorState::Paused) << "should stay in paused";
        expect(result.new_size == 0) << "size should remain 0";
    };
    
    "space in exhale state does not change state"_test = [] {
        auto result = compute_anchor_transition(AnchorState::Exhale, 5, 10, ' ');
        expect(result.new_state == AnchorState::Exhale) << "should stay in exhale";
        // size 仍然会递减
        expect(result.new_size == 4) << "size should decrement";
    };
    
    "state transitions are deterministic"_test = [] {
        // 相同输入应该产生相同输出
        for (int i = 0; i < 10; ++i) {
            auto result1 = compute_anchor_transition(AnchorState::Inhale, 5, 10, ' ');
            auto result2 = compute_anchor_transition(AnchorState::Inhale, 5, 10, ' ');
            expect(result1.new_state == result2.new_state);
            expect(result1.new_size == result2.new_size);
            expect(result1.should_exit == result2.should_exit);
        }
    };
};

// ============================================================================
// Property 6: 输出左边距一致性
// **验证: 需求 6.5**
// ============================================================================
static suite<"Property 6: 输出左边距一致性"> property_6 = [] {
    "print_with_padding adds exactly 4 spaces"_test = [] {
        // 捕获 stdout
        std::stringstream buffer;
        std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
        
        print_with_padding("test");
        
        std::cout.rdbuf(old);
        
        std::string output = buffer.str();
        expect(output.substr(0, 4) == "    ") << "should start with 4 spaces";
        expect(output == "    test") << "output should be '    test'";
    };
    
    "print_with_padding with empty string"_test = [] {
        std::stringstream buffer;
        std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
        
        print_with_padding("");
        
        std::cout.rdbuf(old);
        
        std::string output = buffer.str();
        expect(output == "    ") << "should output only 4 spaces for empty input";
    };
    
    "print_with_padding with newline"_test = [] {
        std::stringstream buffer;
        std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
        
        print_with_padding("hello\n");
        
        std::cout.rdbuf(old);
        
        std::string output = buffer.str();
        expect(output.substr(0, 4) == "    ") << "should start with 4 spaces";
        expect(output == "    hello\n") << "should preserve newline";
    };
    
    "print_with_padding with various texts"_test = [] {
        std::vector<std::string> texts = {
            "Hello",
            "World",
            "🧘 Breathe",
            "Multiple words here",
            "123456"
        };
        
        for (const auto& text : texts) {
            std::stringstream buffer;
            std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
            
            print_with_padding(text);
            
            std::cout.rdbuf(old);
            
            std::string output = buffer.str();
            expect(output.size() >= 4u) << "output should be at least 4 chars";
            expect(output.substr(0, 4) == "    ") << "should start with 4 spaces for: " << text;
        }
    };
};

