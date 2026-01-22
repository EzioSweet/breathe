# 🧘 breathe

> **终端正念呼吸工具 — C++ 实现**

本项目复刻自 Go 语言项目 [zenta](https://github.com/e6a5/zenta)，使用 C++20 重新实现。

本项目使用 AWS Kiro Spec 模式进行复刻

当你在编码时思绪飘散，只需回归呼吸。无追踪、无指标、无干扰——只有纯粹的觉知在你的终端中。

**觉察本身就是修行。** ✨

---

## ⚡ 快速开始

```bash
# 构建
mkdir build && cd build
cmake ..
make

# 使用
./breathe now           # 标准呼吸会话（3个周期）
./breathe now --quick   # 快速呼吸（1个周期）
./breathe anchor        # 交互式呼吸锚定
./breathe reflect       # 晚间反思引导
```

---

## 🌸 为什么选择 breathe?

### **融入你的真实工作流**

1. **觉察**: "我陷入了计划性思维"
2. **回归**: `breathe now --quick`
3. **继续**: 带着觉知回到编码

### **真正的禅意方式**

- ✅ **无追踪** → 觉知不是需要优化的数据
- ✅ **无分析** → 修行本身就是目标
- ✅ **无干扰** → 留在你的终端中
- ✅ **只有呼吸** → 纯粹的正念

### **为开发者打造**

- 终端原生（融入你的工作流）
- 单一可执行文件（无依赖）
- 私密（无数据收集）
- 即时可用

---

## 🌊 优美的呼吸动画

```
       Let's breathe 🌸

    🌬️ Breathe in gently, let your body expand...

                      ○
                    ○ · ○
                     ···
              ○ · · ·   · · · ○
                     ···
                    ○ · ○
                      ·

       Carry this calm with you throughout your day 🙏
```

*纯粹的视觉呼吸引导，配以柔和的动画*

---

## 💡 命令

| 命令 | 周期 | 功能 | 适用场景 |
|------|------|------|----------|
| `breathe now` | 3 周期 | 标准呼吸 + 智慧名言 | 困难任务前 |
| `breathe now --quick` | 1 周期 | 快速呼吸 + 智慧名言 | 思绪飘散时 |
| `breathe now --extended` | 5 周期 | 扩展呼吸 + 智慧名言 | 深度放松 |
| `breathe anchor` | 用户主导 | 交互式锚定呼吸 | 找到自己的节奏 |
| `breathe reflect` | - | 晚间反思引导 | 一天结束时 |

### 选项

| 选项 | 简写 | 说明 |
|------|------|------|
| `--quick` | `-q` | 快速模式（1个周期） |
| `--extended` | `-e` | 扩展模式（5个周期） |
| `--silent` | `-s` | 静默模式（不显示名言） |
| `--simple` | - | 简单动画模式 |
| `--version` | `-v` | 显示版本信息 |
| `--help` | `-h` | 显示帮助信息 |

**组合选项:** `breathe now --quick --silent`（1个周期，无名言）

---

## 🔧 终端兼容性

**精美圆形 vs 简单线条:**

- **大多数终端**: 精美的扩张/收缩呼吸圆形动画
- **macOS Terminal.app**: 自动检测并使用简单线条动画
- **tmux/screen**: 复杂动画运行良好

**强制简单模式:** 添加 `--simple` 到任何命令

```bash
breathe now --simple  # 强制使用简单动画
```

---

## 🚀 构建安装

### 依赖

- CMake 3.16+
- C++20 兼容编译器（GCC 10+, Clang 12+, MSVC 2019+）

### 构建步骤

```bash
# 克隆仓库
git clone <repository-url>
cd breathe

# 构建
mkdir build && cd build
cmake ..
make

# 安装（可选）
sudo make install
```

### 运行测试

```bash
cd build
cmake -DBUILD_TESTS=ON ..
make
ctest
```

---

## 📁 项目结构

```
breathe/
├── CMakeLists.txt          # CMake 构建配置
├── cmake/
│   └── CPM.cmake           # CPM.cmake 依赖管理
├── src/
│   ├── main.cpp            # 程序入口
│   ├── cli/                # 命令行接口
│   ├── breathing/          # 呼吸会话管理
│   ├── quotes/             # 正念名言服务
│   ├── reflection/         # 晚间反思引导
│   ├── terminal/           # 终端控制
│   └── version/            # 版本信息
└── tests/                  # 单元测试
```

---

## 🎯 真正的正念 vs 虚假的正念

**✅ 真正的正念 (breathe 的方式):**

- 觉察思绪何时飘散
- 立即回归呼吸
- 带着觉知继续工作
- 无需测量

**❌ 虚假的正念:**

- 追踪冥想连续天数
- 优化觉知指标
- 量化内心平静
- 让正念变得"高效"

---

## 🌿 哲学

> _"你越安静，就越能听见。"_

**breathe 相信:**

- 正念工具应该融入修行而消失
- 觉察本身就是觉醒
- 开发者需要的是临在，而非生产力技巧
- 真正的禅没有指标

---

## 📄 许可证

MIT License

---

> _"照顾好未来的最好方式，就是照顾好当下这一刻。"_ — 一行禅师

**开始你的正念编码之旅:**

```bash
./breathe now  # 试试看 🙏
```
