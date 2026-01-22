#pragma once

#include <string>
#include <vector>

namespace breathe::reflection {

struct PromptSet {
    std::string title;
    std::vector<std::string> instructions;
    std::string prompt_title;
    std::vector<std::string> prompts;
    std::vector<std::string> closing;
};

// 获取默认反思提示
PromptSet get_default_prompts();

// 运行反思会话
void run_reflection();

} // namespace breathe::reflection
