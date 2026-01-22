#include "cli/cli.hpp"
#include "breathing/session.hpp"
#include "reflection/reflection.hpp"
#include "version/version.hpp"

#include <lyra/lyra.hpp>
#include <iostream>

namespace breathe::cli {

ParseResult parse_args(const std::vector<std::string>& args) {
    ParseResult result;
    
    if (args.empty()) {
        result.command = CommandType::None;
        return result;
    }
    
    std::string command = args[0];
    
    // 版本命令
    if (command == "version" || command == "--version" || command == "-v") {
        result.command = CommandType::Version;
        return result;
    }
    
    // 帮助命令
    if (command == "help" || command == "--help" || command == "-h") {
        result.command = CommandType::Help;
        return result;
    }
    
    // 反思命令
    if (command == "reflect") {
        result.command = CommandType::Reflect;
        return result;
    }
    
    // 锚定命令
    if (command == "anchor") {
        result.command = CommandType::Anchor;
        return result;
    }
    
    // now 命令
    if (command == "now") {
        result.command = CommandType::Now;
        
        bool quick = false;
        bool extended = false;
        bool silent = false;
        bool simple = false;
        bool show_help_flag = false;
        
        auto cli = lyra::cli()
            | lyra::opt(quick)["-q"]["--quick"]("Quick session (1 cycle)")
            | lyra::opt(extended)["-e"]["--extended"]("Extended session (5 cycles)")
            | lyra::opt(silent)["-s"]["--silent"]("Don't show quote")
            | lyra::opt(simple)["--simple"]("Use simple animation")
            | lyra::help(show_help_flag);
        
        // 构建参数数组（跳过 "now" 命令）
        std::vector<const char*> argv_ptrs;
        argv_ptrs.push_back("breathe");  // 程序名占位
        for (size_t i = 1; i < args.size(); ++i) {
            argv_ptrs.push_back(args[i].c_str());
        }
        
        auto parse_result = cli.parse({static_cast<int>(argv_ptrs.size()), argv_ptrs.data()});
        
        if (!parse_result) {
            result.parse_error = true;
            result.error_message = parse_result.message();
            return result;
        }
        
        if (show_help_flag) {
            result.command = CommandType::Help;
            return result;
        }
        
        if (quick) {
            result.now_options.cycles = 1;
        } else if (extended) {
            result.now_options.cycles = 5;
        }
        
        result.now_options.show_quote = !silent;
        result.now_options.simple_mode = simple;
        
        return result;
    }
    
    // 未知命令
    result.command = CommandType::Unknown;
    result.unknown_command = command;
    return result;
}

void show_help(const std::string& program_name) {
    std::cout << "breathe - " << version::DESCRIPTION << "\n\n";
    std::cout << "Usage:\n";
    std::cout << "  " << program_name << " now [options]    Start a breathing session\n";
    std::cout << "  " << program_name << " anchor           Start interactive anchor mode\n";
    std::cout << "  " << program_name << " reflect          Start evening reflection\n";
    std::cout << "  " << program_name << " help             Show this help message\n";
    std::cout << "  " << program_name << " version          Show version information\n";
    std::cout << "\n";
    std::cout << "Options for 'now':\n";
    std::cout << "  -q, --quick      Quick session (1 cycle)\n";
    std::cout << "  -e, --extended   Extended session (5 cycles)\n";
    std::cout << "  -s, --silent     Don't show quote after session\n";
    std::cout << "  --simple         Use simple line animation\n";
}

void show_version(const std::string& program_name) {
    std::cout << program_name << " version " << version::VERSION << "\n";
}

void handle_now(const NowOptions& options) {
    breathing::SessionConfig config;
    config.cycles = options.cycles;
    config.show_quote = options.show_quote;
    config.simple_mode = options.simple_mode;
    
    breathing::Session session(config);
    session.start();
}

void handle_anchor() {
    breathing::SessionConfig config;
    breathing::Session session(config);
    session.start_anchor();
}

void handle_reflect() {
    reflection::run_reflection();
}

void handle_unknown(const std::string& command, const std::string& program_name) {
    std::cerr << "Unknown command: " << command << "\n";
    std::cerr << "Run '" << program_name << " help' for usage.\n";
}

int run(int argc, char* argv[]) {
    std::string program_name = argv[0];
    
    // 提取程序名
    auto pos = program_name.find_last_of("/\\");
    if (pos != std::string::npos) {
        program_name = program_name.substr(pos + 1);
    }
    
    // 构建参数向量（跳过程序名）
    std::vector<std::string> args;
    for (int i = 1; i < argc; ++i) {
        args.push_back(argv[i]);
    }
    
    ParseResult result = parse_args(args);
    
    if (result.parse_error) {
        std::cerr << "Error: " << result.error_message << "\n";
        return 1;
    }
    
    switch (result.command) {
        case CommandType::None:
        case CommandType::Help:
            show_help(program_name);
            return 0;
        case CommandType::Version:
            show_version(program_name);
            return 0;
        case CommandType::Reflect:
            handle_reflect();
            return 0;
        case CommandType::Anchor:
            handle_anchor();
            return 0;
        case CommandType::Now:
            handle_now(result.now_options);
            return 0;
        case CommandType::Unknown:
            handle_unknown(result.unknown_command, program_name);
            return 1;
    }
    
    return 0;
}

} // namespace breathe::cli
