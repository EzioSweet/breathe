#pragma once

#include <string>
#include <vector>
#include <utility>

namespace breathe::quotes {

class QuoteService {
public:
    QuoteService();
    
    // 获取随机名言
    std::string get_random_quote() const;
    
    // 获取所有名言
    std::vector<std::string> get_all_quotes() const;
    
    // 获取名言数量
    size_t quote_count() const;

private:
    std::vector<std::string> quotes_;
};

// 解析名言中的表情符号
std::pair<std::string, std::string> parse_quote_emoji(const std::string& quote);

// 文本换行
std::vector<std::string> wrap_text(const std::string& text, int max_width = 50);

// 美观显示名言（打字机效果）
void display_beautifully(const std::string& quote);

} // namespace breathe::quotes
