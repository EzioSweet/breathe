#pragma once

#include <functional>
#include <string>

#ifdef _WIN32
#include <windows.h>
#else
#include <termios.h>
#endif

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
