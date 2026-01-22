# 需求文档

## 简介

breathe 是一个用 C++ 实现的终端正念呼吸工具，复刻自 Go 语言项目 zenta。该工具帮助开发者在编码时保持专注和平静，提供呼吸引导、交互式呼吸锚定和晚间反思功能。

## 术语表

- **Breathe_CLI**: 命令行界面应用程序，处理用户输入和命令路由
- **Breathing_Session**: 呼吸会话管理器，控制呼吸周期和可视化
- **Quote_Service**: 名言服务，管理和显示正念名言
- **Reflection_Service**: 反思服务，提供晚间反思引导
- **Terminal_Renderer**: 终端渲染器，处理 ANSI 转义序列和动画显示
- **Anchor_Mode**: 锚定模式，交互式呼吸控制（用户按键切换呼吸阶段）
- **Breathing_Cycle**: 呼吸周期，包含吸气→屏息→呼气→休息四个阶段
- **Simple_Animation**: 简单动画模式，使用线条字符显示呼吸进度
- **Complex_Animation**: 复杂动画模式，使用圆形图案显示呼吸可视化

## 需求

### 需求 1：命令行界面

**用户故事：** 作为开发者，我希望通过简洁的命令行界面使用呼吸工具，以便快速开始正念练习。

#### 验收标准

1. WHEN 用户执行 `breathe now` 命令 THEN Breathe_CLI SHALL 启动默认 3 次循环的呼吸会话
2. WHEN 用户执行 `breathe now --quick` 或 `breathe now -q` THEN Breathe_CLI SHALL 启动 1 次循环的快速呼吸会话
3. WHEN 用户执行 `breathe now --extended` 或 `breathe now -e` THEN Breathe_CLI SHALL 启动 5 次循环的扩展呼吸会话
4. WHEN 用户执行 `breathe now --silent` 或 `breathe now -s` THEN Breathe_CLI SHALL 启动不显示名言的呼吸会话
5. WHEN 用户执行 `breathe now --simple` THEN Breathe_CLI SHALL 使用简单线条动画模式
6. WHEN 用户执行 `breathe anchor` THEN Breathe_CLI SHALL 启动交互式呼吸锚定模式
7. WHEN 用户执行 `breathe reflect` THEN Breathe_CLI SHALL 启动晚间反思引导
8. WHEN 用户执行 `breathe help` THEN Breathe_CLI SHALL 显示帮助信息
9. WHEN 用户执行 `breathe version` 或 `breathe --version` 或 `breathe -v` THEN Breathe_CLI SHALL 显示版本信息
10. WHEN 用户执行未知命令 THEN Breathe_CLI SHALL 显示错误信息并提示使用 help 命令

### 需求 2：呼吸会话管理

**用户故事：** 作为用户，我希望有引导式的呼吸练习，以便按照科学的呼吸节奏进行放松。

#### 验收标准

1. THE Breathing_Session SHALL 执行标准呼吸周期：吸气(4秒) → 屏息(4秒) → 呼气(4秒) → 休息(4秒)
2. WHEN 呼吸会话开始 THEN Terminal_Renderer SHALL 隐藏终端光标
3. WHEN 呼吸会话结束 THEN Terminal_Renderer SHALL 恢复终端光标显示
4. WHEN 用户按下 Ctrl+C 中断会话 THEN Breathing_Session SHALL 优雅退出并恢复终端状态
5. WHEN 使用简单动画模式 THEN Terminal_Renderer SHALL 使用线条字符（·○●）显示呼吸进度
6. WHEN 使用复杂动画模式 THEN Terminal_Renderer SHALL 使用圆形图案显示呼吸可视化
7. WHEN 每个呼吸阶段开始 THEN Terminal_Renderer SHALL 显示对应的引导文字和表情符号
8. WHEN 多个呼吸周期之间 THEN Breathing_Session SHALL 显示过渡提示并短暂休息

### 需求 3：交互式呼吸锚定

**用户故事：** 作为用户，我希望能够按照自己的节奏控制呼吸，以便更好地感知和调节呼吸。

#### 验收标准

1. WHEN 锚定模式启动 THEN Anchor_Mode SHALL 进入终端 raw 模式以读取单个按键
2. WHEN 用户按下空格键 THEN Anchor_Mode SHALL 在吸气和呼气阶段之间切换
3. WHEN 用户按下 'q' 或 'Q' 或 Ctrl+C THEN Anchor_Mode SHALL 退出并恢复终端状态
4. WHILE 处于吸气阶段 THEN Terminal_Renderer SHALL 逐渐增加可视化大小
5. WHILE 处于呼气阶段 THEN Terminal_Renderer SHALL 逐渐减小可视化大小
6. WHEN 呼气完成（大小为0） THEN Anchor_Mode SHALL 进入暂停状态等待用户按空格开始新周期
7. THE Anchor_Mode SHALL 以约 90 毫秒的间隔更新可视化显示

### 需求 4：正念名言显示

**用户故事：** 作为用户，我希望在呼吸练习后看到正念名言，以便获得精神上的启发。

#### 验收标准

1. THE Quote_Service SHALL 包含至少 25 条内置正念名言
2. WHEN 请求名言 THEN Quote_Service SHALL 随机选择一条名言返回
3. WHEN 显示名言 THEN Terminal_Renderer SHALL 使用打字机效果逐字显示
4. WHEN 名言包含表情符号前缀 THEN Terminal_Renderer SHALL 正确解析并显示表情符号
5. WHEN 名言文本过长 THEN Terminal_Renderer SHALL 自动换行（最大宽度 50 字符）
6. THE Quote_Service SHALL 使用加密安全的随机数生成器选择名言

### 需求 5：晚间反思引导

**用户故事：** 作为用户，我希望有引导式的晚间反思，以便回顾一天的思维模式。

#### 验收标准

1. WHEN 反思会话开始 THEN Reflection_Service SHALL 显示标题和初始引导语
2. THE Reflection_Service SHALL 引导用户闭眼并进行三次深呼吸
3. THE Reflection_Service SHALL 依次显示反思提示问题，每个问题间隔 8 秒
4. WHEN 反思会话结束 THEN Reflection_Service SHALL 显示结束语和鼓励信息
5. THE Reflection_Service SHALL 在各部分之间使用适当的时间间隔（1-5秒）

### 需求 6：终端渲染

**用户故事：** 作为用户，我希望在各种终端环境中都能正常使用该工具。

#### 验收标准

1. THE Terminal_Renderer SHALL 使用 ANSI 转义序列控制光标位置和显示
2. THE Terminal_Renderer SHALL 支持光标隐藏/显示（\033[?25l 和 \033[?25h）
3. THE Terminal_Renderer SHALL 支持光标位置保存/恢复（\033[s 和 \033[u）
4. THE Terminal_Renderer SHALL 支持相对光标移动（上下左右）
5. THE Terminal_Renderer SHALL 在所有输出中使用一致的左边距（4 个空格）
6. IF 终端不支持 raw 模式 THEN Anchor_Mode SHALL 显示错误信息并建议使用 now 命令

### 需求 7：跨平台支持

**用户故事：** 作为开发者，我希望该工具能在 Linux、macOS 和 Windows 上运行。

#### 验收标准

1. THE Breathe_CLI SHALL 在 Linux 系统上正常编译和运行
2. THE Breathe_CLI SHALL 在 macOS 系统上正常编译和运行
3. THE Breathe_CLI SHALL 在 Windows 系统上正常编译和运行
4. WHEN 在 macOS Terminal.app 中运行 THEN Breathing_Session SHALL 自动使用简单动画模式
5. THE Breathe_CLI SHALL 使用 CMake 和 CPM.cmake 管理构建和依赖
6. THE Breathe_CLI SHALL 使用 lyra 库处理命令行参数解析
