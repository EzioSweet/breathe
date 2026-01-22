#pragma once

#include <string>
#include <vector>

namespace breathe::cli {

struct NowOptions {
    int cycles = 3;           // 呼吸周期数
    bool show_quote = true;   // 是否显示名言
    bool simple_mode = false; // 是否使用简单动画
};

// 命令类型
enum class CommandType {
    Now,
    Anchor,
    Reflect,
    Help,
    Version,
    Unknown,
    None  // 无参数时
};

// 解析结果
struct ParseResult {
    CommandType command = CommandType::None;
    NowOptions now_options;
    std::string unknown_command;  // 用于未知命令
    bool parse_error = false;
    std::string error_message;
};

// 解析命令行参数（用于测试）
ParseResult parse_args(const std::vector<std::string>& args);

// 显示帮助信息
void show_help(const std::string& program_name);

// 显示版本信息
void show_version(const std::string& program_name);

// 处理 now 命令
void handle_now(const NowOptions& options);

// 处理 anchor 命令
void handle_anchor();

// 处理 reflect 命令
void handle_reflect();

// 处理未知命令
void handle_unknown(const std::string& command, const std::string& program_name);

// 解析命令行参数并执行
int run(int argc, char* argv[]);

} // namespace breathe::cli
