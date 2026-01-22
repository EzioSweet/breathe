#pragma once

#include <string>
#include <vector>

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
    
    // 复杂动画辅助函数
    void show_breathing_guidance(const std::string& emoji, const std::string& phase, const std::string& instruction);
    void animate_breathing_circle(const std::string& breath_type, int duration);
    void clear_breathing_display();
};

// 带左边距打印
void print_with_padding(const std::string& text);

// 添加段落间距
void add_section_spacing();

// 添加底部间距
void add_bottom_padding();

// 锚定模式状态
enum class AnchorState {
    Paused,
    Inhale,
    Exhale
};

// 锚定模式状态转换结果
struct AnchorTransitionResult {
    AnchorState new_state;
    int new_size;
    bool should_exit;
};

// 计算锚定模式状态转换（用于测试）
AnchorTransitionResult compute_anchor_transition(
    AnchorState current_state,
    int current_size,
    int max_size,
    int input_char  // -1 表示无输入, ' ' 表示空格, 'q'/'Q'/3 表示退出
);

} // namespace breathe::breathing
