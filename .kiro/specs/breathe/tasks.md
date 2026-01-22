# 实现计划: breathe

## 概述

将 breathe 正念呼吸工具的设计转换为可执行的编码任务。采用增量开发方式，每个任务都建立在前一个任务的基础上，确保代码始终可编译和测试。

## 任务

- [x] 1. 项目基础设施搭建
  - [x] 1.1 配置 CMakeLists.txt，设置 C++17 标准，添加 CPM.cmake 和 lyra 依赖
    - 配置项目名称为 breathe
    - 添加 lyra 命令行解析库
    - 添加 boost-ext/ut 测试库
    - 设置跨平台编译选项
    - _需求: 7.5, 7.6_
  - [x] 1.2 创建基本目录结构和空的模块文件
    - 创建 src/cli/, src/breathing/, src/quotes/, src/reflection/, src/terminal/, src/version/ 目录
    - 创建各模块的 .hpp 和 .cpp 文件骨架
    - _需求: 7.5_

- [x] 2. 版本和终端基础模块
  - [x] 2.1 实现 version/version.hpp
    - 定义 VERSION 常量 "1.0.0"
    - 定义 DESCRIPTION 常量
    - _需求: 1.9_
  - [x] 2.2 实现 terminal/terminal.hpp 和 terminal.cpp
    - 实现 CursorHider RAII 类
    - 实现光标控制函数（hide_cursor, show_cursor, save_cursor, restore_cursor）
    - 实现光标移动函数（move_up, move_down, move_to_column, clear_line）
    - 实现 is_apple_terminal() 检测函数
    - 实现跨平台 RawMode RAII 类
    - 实现 read_char_nonblocking() 函数
    - 实现信号处理 setup_signal_handler()
    - _需求: 6.1, 6.2, 6.3, 6.4, 7.1, 7.2, 7.3, 7.4_

- [x] 3. 名言服务模块
  - [x] 3.1 实现 quotes/quotes.hpp 和 quotes.cpp
    - 定义 25 条内置名言
    - 实现 QuoteService 类
    - 实现 get_random_quote() 使用 <random> 库
    - 实现 get_all_quotes() 和 quote_count()
    - 实现 parse_quote_emoji() 函数
    - 实现 wrap_text() 文本换行函数
    - 实现 display_beautifully() 打字机效果显示
    - _需求: 4.1, 4.2, 4.3, 4.4, 4.5, 4.6_
  - [x] 3.2 编写名言服务属性测试
    - **Property 3: 名言随机选择有效性**
    - **验证: 需求 4.2**
  - [x] 3.3 编写表情符号解析属性测试
    - **Property 4: 表情符号解析正确性**
    - **验证: 需求 4.4**
  - [x] 3.4 编写文本换行属性测试
    - **Property 5: 文本换行正确性**
    - **验证: 需求 4.5**

- [x] 4. 检查点 - 确保名言模块测试通过
  - 确保所有测试通过，如有问题请询问用户。

- [x] 5. 呼吸会话模块
  - [x] 5.1 实现 breathing/session.hpp 和 session.cpp 基础结构
    - 定义 Phase 枚举（Inhale, Hold, Exhale, Rest）
    - 定义 SessionConfig 结构体
    - 实现 Session 类构造函数
    - 实现 print_with_padding(), add_section_spacing(), add_bottom_padding() 工具函数
    - _需求: 2.1, 6.5_
  - [x] 5.2 实现简单动画呼吸会话
    - 定义动画图案常量（INHALE_PATTERNS, HOLD_PATTERNS 等）
    - 实现 run_simple_session() 方法
    - 实现 draw_simple_phase() 方法
    - _需求: 2.5, 2.7, 2.8_
  - [x] 5.3 实现复杂动画呼吸会话
    - 实现 run_complex_session() 方法
    - 实现圆形动画绘制函数
    - _需求: 2.6, 2.7_
  - [x] 5.4 实现 start() 方法整合呼吸会话
    - 根据 simple_mode 选择动画模式
    - 集成光标隐藏/恢复
    - 集成信号处理
    - _需求: 2.2, 2.3, 2.4_
  - [x] 5.5 实现锚定模式
    - 实现 start_anchor() 方法
    - 实现 run_anchor_loop() 主循环
    - 实现 draw_anchor_visual() 可视化
    - 实现状态机逻辑（inhale → exhale → paused）
    - _需求: 3.1, 3.2, 3.3, 3.4, 3.5, 3.6, 3.7_
  - [x] 5.6 编写锚定模式状态转换属性测试
    - **Property 2: 锚定模式状态转换正确性**
    - **验证: 需求 3.2, 3.3, 3.6**
  - [x] 5.7 编写输出左边距属性测试
    - **Property 6: 输出左边距一致性**
    - **验证: 需求 6.5**

- [x] 6. 检查点 - 确保呼吸模块测试通过
  - 确保所有测试通过，如有问题请询问用户。

- [x] 7. 反思服务模块
  - [x] 7.1 实现 reflection/reflection.hpp 和 reflection.cpp
    - 定义 PromptSet 结构体
    - 实现 get_default_prompts() 返回默认反思提示
    - 实现 run_reflection() 运行反思会话
    - _需求: 5.1, 5.2, 5.3, 5.4, 5.5_

- [x] 8. 命令行接口模块
  - [x] 8.1 实现 cli/cli.hpp 和 cli.cpp
    - 定义 NowOptions 结构体
    - 使用 lyra 库实现参数解析
    - 实现 show_help() 显示帮助信息
    - 实现 show_version() 显示版本信息
    - 实现 handle_now() 处理 now 命令
    - 实现 handle_anchor() 处理 anchor 命令
    - 实现 handle_reflect() 处理 reflect 命令
    - 实现 handle_unknown() 处理未知命令
    - 实现 run() 主入口函数
    - _需求: 1.1, 1.2, 1.3, 1.4, 1.5, 1.6, 1.7, 1.8, 1.9, 1.10_
  - [x] 8.2 编写命令行参数解析属性测试
    - **Property 1: 命令行参数解析正确性**
    - **验证: 需求 1.1, 1.2, 1.3, 1.4, 1.5, 1.9, 1.10**

- [x] 9. 主程序入口
  - [x] 9.1 实现 main.cpp
    - 调用 cli::run() 处理命令行
    - _需求: 1.1-1.10_

- [x] 10. 最终检查点 - 确保所有测试通过
  - 确保所有测试通过，如有问题请询问用户。
  - 验证 `breathe now`、`breathe anchor`、`breathe reflect`、`breathe help`、`breathe version` 命令正常工作

## 备注

- 每个任务都引用了具体的需求以便追溯
- 检查点确保增量验证
- 属性测试验证通用正确性属性
- 单元测试验证特定示例和边界情况
