// CLI 参数解析测试
// Feature: breathe, Property 1: 命令行参数解析正确性
// **验证: 需求 1.1, 1.2, 1.3, 1.4, 1.5, 1.9, 1.10**

#include <boost/ut.hpp>
#include <vector>
#include <string>
#include "cli/cli.hpp"

using namespace boost::ut;
using namespace breathe::cli;

// ============================================================================
// Property 1: 命令行参数解析正确性
// **验证: 需求 1.1, 1.2, 1.3, 1.4, 1.5, 1.9, 1.10**
// ============================================================================
static suite<"Property 1: 命令行参数解析正确性"> property_1 = [] {
    // 需求 1.1: breathe now 启动默认 3 次循环
    "now command defaults to 3 cycles"_test = [] {
        auto result = parse_args({"now"});
        expect(result.command == CommandType::Now) << "should be Now command";
        expect(result.now_options.cycles == 3) << "default cycles should be 3";
        expect(result.now_options.show_quote == true) << "default show_quote should be true";
        expect(result.now_options.simple_mode == false) << "default simple_mode should be false";
        expect(!result.parse_error) << "should not have parse error";
    };
    
    // 需求 1.2: --quick 或 -q 启动 1 次循环
    "now --quick sets cycles to 1"_test = [] {
        auto result = parse_args({"now", "--quick"});
        expect(result.command == CommandType::Now) << "should be Now command";
        expect(result.now_options.cycles == 1) << "cycles should be 1 with --quick";
    };
    
    "now -q sets cycles to 1"_test = [] {
        auto result = parse_args({"now", "-q"});
        expect(result.command == CommandType::Now) << "should be Now command";
        expect(result.now_options.cycles == 1) << "cycles should be 1 with -q";
    };
    
    // 需求 1.3: --extended 或 -e 启动 5 次循环
    "now --extended sets cycles to 5"_test = [] {
        auto result = parse_args({"now", "--extended"});
        expect(result.command == CommandType::Now) << "should be Now command";
        expect(result.now_options.cycles == 5) << "cycles should be 5 with --extended";
    };
    
    "now -e sets cycles to 5"_test = [] {
        auto result = parse_args({"now", "-e"});
        expect(result.command == CommandType::Now) << "should be Now command";
        expect(result.now_options.cycles == 5) << "cycles should be 5 with -e";
    };
    
    // 需求 1.4: --silent 或 -s 不显示名言
    "now --silent sets show_quote to false"_test = [] {
        auto result = parse_args({"now", "--silent"});
        expect(result.command == CommandType::Now) << "should be Now command";
        expect(result.now_options.show_quote == false) << "show_quote should be false";
    };
    
    "now -s sets show_quote to false"_test = [] {
        auto result = parse_args({"now", "-s"});
        expect(result.command == CommandType::Now) << "should be Now command";
        expect(result.now_options.show_quote == false) << "show_quote should be false with -s";
    };
    
    // 需求 1.5: --simple 使用简单动画
    "now --simple sets simple_mode to true"_test = [] {
        auto result = parse_args({"now", "--simple"});
        expect(result.command == CommandType::Now) << "should be Now command";
        expect(result.now_options.simple_mode == true) << "simple_mode should be true";
    };
    
    // 需求 1.9: version, --version, -v 显示版本
    "version command is recognized"_test = [] {
        auto result = parse_args({"version"});
        expect(result.command == CommandType::Version) << "should be Version command";
    };
    
    "--version is recognized"_test = [] {
        auto result = parse_args({"--version"});
        expect(result.command == CommandType::Version) << "should be Version command";
    };
    
    "-v is recognized"_test = [] {
        auto result = parse_args({"-v"});
        expect(result.command == CommandType::Version) << "should be Version command";
    };
    
    // 需求 1.10: 未知命令识别
    "unknown command is recognized"_test = [] {
        auto result = parse_args({"foobar"});
        expect(result.command == CommandType::Unknown) << "should be Unknown command";
        expect(result.unknown_command == "foobar") << "unknown_command should be foobar";
    };
    
    // 其他命令测试
    "help command is recognized"_test = [] {
        auto result = parse_args({"help"});
        expect(result.command == CommandType::Help) << "should be Help command";
    };
    
    "anchor command is recognized"_test = [] {
        auto result = parse_args({"anchor"});
        expect(result.command == CommandType::Anchor) << "should be Anchor command";
    };
    
    "reflect command is recognized"_test = [] {
        auto result = parse_args({"reflect"});
        expect(result.command == CommandType::Reflect) << "should be Reflect command";
    };
    
    "empty args returns None"_test = [] {
        auto result = parse_args({});
        expect(result.command == CommandType::None) << "should be None command";
    };
    
    // 组合选项测试
    "now with multiple options"_test = [] {
        auto result = parse_args({"now", "-q", "-s", "--simple"});
        expect(result.command == CommandType::Now) << "should be Now command";
        expect(result.now_options.cycles == 1) << "cycles should be 1";
        expect(result.now_options.show_quote == false) << "show_quote should be false";
        expect(result.now_options.simple_mode == true) << "simple_mode should be true";
    };
};
