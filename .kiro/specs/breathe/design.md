# 设计文档

## 概述

breathe 是一个 C++ 终端正念呼吸工具，采用模块化架构设计。项目使用 CMake 构建系统，通过 CPM.cmake 管理依赖，使用 lyra 库处理命令行参数。

核心设计原则：
- 单一可执行文件
- 模块化组件设计
- 跨平台兼容性
- 优雅的终端交互体验

## 架构

```mermaid
graph TB
    subgraph "breathe CLI"
        Main[main.cpp]
        CLI[cli/cli.hpp]
    end
    
    subgraph "核心模块"
        Breathing[breathing/session.hpp]
        Quotes[quotes/quotes.hpp]
        Reflection[reflection/reflection.hpp]
    end
    
    subgraph "基础设施"
        Terminal[terminal/terminal.hpp]
        Version[version/version.hpp]
    end
    
    Main --> CLI
    CLI --> Breathing
    CLI --> Quotes
    CLI --> Reflection
    CLI --> Version
    Breathing --> Terminal
    Breathing --> Quotes
    Reflection --> Terminal
    Quotes --> Terminal
```

## 组件和接口

### 1. 命令行接口 (cli/cli.hpp)

负责解析命令行参数并路由到相应的处理函数。

```cpp
namespace breathe::cli {

struct NowOptions {
    int cycles = 3;           // 呼吸周期数
    bool show_quote = true;   // 是否显示名言
    bool simple_mode = false; // 是否使用简单动画
};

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
```

### 2. 呼吸会话 (breathing/session.hpp)

管理呼吸会话的核心逻辑，包括计时、动画和用户交互。

```cpp
namespace breathe::breathing {

// 呼吸阶段
enum class Phase {
    Inhale,   // 吸气
    Hold,     // 屏息
    Exhale,   // 呼气
    Rest      // 休息
};

// 会话配置
struct SessionConfig {
    int cycles = 3;
    int inhale_duration = 4;  // 秒
    int hold_duration = 4;
    int exhale_duration = 4;
    int rest_duration = 4;
    bool simple_mode = false;
    bool show_quote = true;
};

class Session {
public:
    explicit Session(const SessionConfig& config = {});
    
    // 开始呼吸会话
    void start();
    
    // 开始锚定模式
    void start_anchor();
    
    // 是否显示名言
    bool should_show_quote() const;

private:
    SessionConfig config_;
    
    // 简单动画呼吸会话
    void run_simple_session();
    
    // 复杂动画呼吸会话
    void run_complex_session();
    
    // 绘制简单阶段动画
    void draw_simple_phase(const std::string& emoji, 
                           const std::string& instruction,
                           int duration,
                           const std::vector<std::string>& patterns);
    
    // 锚定模式主循环
    void run_anchor_loop();
    
    // 绘制锚定可视化
    void draw_anchor_visual(int size, int max_size, const std::string& phase);
};

// 带左边距打印
void print_with_padding(const std::string& text);

// 添加段落间距
void add_section_spacing();

// 添加底部间距
void add_bottom_padding();

} // namespace breathe::breathing
```

### 3. 名言服务 (quotes/quotes.hpp)

管理正念名言的存储和随机选择。

```cpp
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
```

### 4. 反思服务 (reflection/reflection.hpp)

提供晚间反思引导功能。

```cpp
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
```

### 5. 终端控制 (terminal/terminal.hpp)

封装终端操作，包括光标控制、raw 模式和信号处理。

```cpp
namespace breathe::terminal {

// RAII 光标隐藏器
class CursorHider {
public:
    CursorHider();
    ~CursorHider();
    
    CursorHider(const CursorHider&) = delete;
    CursorHider& operator=(const CursorHider&) = delete;
};

// RAII Raw 模式
class RawMode {
public:
    RawMode();
    ~RawMode();
    
    bool is_valid() const;
    
    RawMode(const RawMode&) = delete;
    RawMode& operator=(const RawMode&) = delete;

private:
    bool valid_ = false;
#ifdef _WIN32
    DWORD old_mode_;
#else
    struct termios old_termios_;
#endif
};

// 光标控制
void hide_cursor();
void show_cursor();
void save_cursor();
void restore_cursor();
void move_up(int lines);
void move_down(int lines);
void move_to_column(int col);
void clear_line();

// 非阻塞读取单个字符（返回 -1 表示无输入）
int read_char_nonblocking();

// 检测是否为 Apple Terminal
bool is_apple_terminal();

// 检测终端是否支持 raw 模式
bool supports_raw_mode();

// 设置信号处理（Ctrl+C）
void setup_signal_handler(std::function<void()> cleanup);

} // namespace breathe::terminal
```

### 6. 版本信息 (version/version.hpp)

```cpp
namespace breathe::version {

constexpr const char* VERSION = "1.0.0";
constexpr const char* DESCRIPTION = "mindfulness for terminal users";

} // namespace breathe::version
```

## 数据模型

### 内置名言列表

```cpp
const std::vector<std::string> BUILTIN_QUOTES = {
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
```

### 反思提示数据

```cpp
const PromptSet DEFAULT_PROMPTS = {
    .title = "🕯️  Evening Reflection",
    .instructions = {
        "   Close your eyes for a moment...",
        "   Take three deep breaths..."
    },
    .prompt_title = "   📝 Gentle reflection:",
    .prompts = {
        "      • What thoughts kept pulling you away today?",
        "      • Were there moments when you were truly present?",
        "      • What patterns do you notice in your mind?"
    },
    .closing = {
        "   These are just thoughts. They come and go like clouds.",
        "   The noticing itself is the practice. 🙏"
    }
};
```

### 简单动画模式的图案

```cpp
// 吸气阶段图案
const std::vector<std::string> INHALE_PATTERNS = {
    "·", "○", "○○", "●○○", "●●○○", "●●●○", "●●●●"
};

// 屏息阶段图案
const std::vector<std::string> HOLD_PATTERNS = {
    "●●●●", "●●●●", "●●●●", "●●●●"
};

// 呼气阶段图案
const std::vector<std::string> EXHALE_PATTERNS = {
    "●●●●", "●●●○", "●●○○", "●○○○", "○○○○", "○○  ", "○   "
};

// 休息阶段图案
const std::vector<std::string> REST_PATTERNS = {
    "·", "·", "·", "·"
};
```

## 项目结构

```
breathe/
├── CMakeLists.txt
├── cmake/
│   └── CPM.cmake
├── src/
│   ├── main.cpp
│   ├── cli/
│   │   ├── cli.hpp
│   │   └── cli.cpp
│   ├── breathing/
│   │   ├── session.hpp
│   │   └── session.cpp
│   ├── quotes/
│   │   ├── quotes.hpp
│   │   └── quotes.cpp
│   ├── reflection/
│   │   ├── reflection.hpp
│   │   └── reflection.cpp
│   ├── terminal/
│   │   ├── terminal.hpp
│   │   └── terminal.cpp
│   └── version/
│       └── version.hpp
└── tests/
    ├── test_quotes.cpp
    ├── test_breathing.cpp
    └── test_reflection.cpp
```



## 正确性属性

*正确性属性是一种应该在系统所有有效执行中保持为真的特征或行为——本质上是关于系统应该做什么的形式化陈述。属性作为人类可读规范和机器可验证正确性保证之间的桥梁。*

### Property 1: 命令行参数解析正确性

*对于任意* 有效的命令行参数组合，解析后的配置应该正确反映参数的语义：
- `--quick` 或 `-q` → cycles = 1
- `--extended` 或 `-e` → cycles = 5
- 无周期参数 → cycles = 3（默认）
- `--silent` 或 `-s` → show_quote = false
- `--simple` → simple_mode = true
- `version`、`--version` 或 `-v` → 识别为版本命令
- 未知命令 → 识别为未知命令

**验证: 需求 1.1, 1.2, 1.3, 1.4, 1.5, 1.9, 1.10**

### Property 2: 锚定模式状态转换正确性

*对于任意* 锚定模式状态和用户输入，状态转换应该遵循以下规则：
- 在 "inhale" 状态按空格 → 转换到 "exhale" 状态
- 在 "paused" 状态按空格 → 转换到 "inhale" 状态
- 在 "exhale" 状态且 size > 0 → 保持 "exhale" 状态
- 在 "exhale" 状态且 size = 0 → 转换到 "paused" 状态
- 按 'q'、'Q' 或 Ctrl+C → 退出

**验证: 需求 3.2, 3.3, 3.6**

### Property 3: 名言随机选择有效性

*对于任意* 调用 `get_random_quote()`，返回的名言必须是内置名言列表中的一条。

**验证: 需求 4.2**

### Property 4: 表情符号解析正确性

*对于任意* 以表情符号开头的名言字符串，`parse_quote_emoji()` 应该正确分离表情符号和文本内容。对于不以表情符号开头的字符串，应该返回默认表情符号 "💭"。

**验证: 需求 4.4**

### Property 5: 文本换行正确性

*对于任意* 输入文本和最大宽度，`wrap_text()` 返回的每一行长度都不应超过最大宽度（除非单个单词本身超过最大宽度），且所有原始单词都应该被保留。

**验证: 需求 4.5**

### Property 6: 输出左边距一致性

*对于任意* 输入文本，`print_with_padding()` 的输出应该以恰好 4 个空格开头。

**验证: 需求 6.5**

## 错误处理

### 终端错误

| 错误场景 | 处理方式 |
|---------|---------|
| 终端不支持 raw 模式 | 显示错误信息，建议使用 `now` 命令 |
| 信号中断 (Ctrl+C) | 恢复终端状态，优雅退出 |
| 标准输入不是终端 | 锚定模式返回错误 |

### 命令行错误

| 错误场景 | 处理方式 |
|---------|---------|
| 未知命令 | 显示错误信息，提示使用 `help` |
| 无参数 | 显示帮助信息 |

### 随机数生成错误

| 错误场景 | 处理方式 |
|---------|---------|
| 随机数生成失败 | 回退到返回第一条名言 |

## 测试策略

### 双重测试方法

本项目采用单元测试和属性测试相结合的方式：

- **单元测试**: 验证特定示例、边界情况和错误条件
- **属性测试**: 验证跨所有输入的通用属性

### 属性测试配置

- 使用 [boost-ext/ut](https://github.com/boost-ext/ut) 作为 C++ 单元测试框架
- 使用 ut 的 `expect` 断言和 `test` 宏编写测试
- 每个测试用注释标记对应的设计属性
- 标记格式: **Feature: breathe, Property {number}: {property_text}**

### 测试文件结构

```
tests/
├── test_cli.cpp           # CLI 参数解析测试
├── test_quotes.cpp        # 名言服务测试
├── test_breathing.cpp     # 呼吸会话测试
├── test_terminal.cpp      # 终端工具测试
└── test_reflection.cpp    # 反思服务测试
```

### 属性测试覆盖

| 属性 | 测试文件 | 测试类型 |
|-----|---------|---------|
| Property 1 | test_cli.cpp | 属性测试 |
| Property 2 | test_breathing.cpp | 属性测试 |
| Property 3 | test_quotes.cpp | 属性测试 |
| Property 4 | test_quotes.cpp | 属性测试 |
| Property 5 | test_quotes.cpp | 属性测试 |
| Property 6 | test_breathing.cpp | 属性测试 |

### 单元测试覆盖

- 默认配置值验证
- 反思提示数据完整性
- 名言数量验证（≥25条）
- 边界情况（空输入、超长输入）
