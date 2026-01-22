#include "terminal/terminal.hpp"

#include <iostream>
#include <csignal>

#ifdef _WIN32
#include <conio.h>
#else
#include <unistd.h>
#include <sys/select.h>
#endif

namespace breathe::terminal {

namespace {
    std::function<void()> g_cleanup_handler;
    
    void signal_handler(int) {
        if (g_cleanup_handler) {
            g_cleanup_handler();
        }
        std::exit(0);
    }
}

// CursorHider implementation
CursorHider::CursorHider() {
    hide_cursor();
}

CursorHider::~CursorHider() {
    show_cursor();
}

// RawMode implementation
RawMode::RawMode() {
#ifdef _WIN32
    HANDLE hStdin = GetStdHandle(STD_INPUT_HANDLE);
    if (hStdin == INVALID_HANDLE_VALUE) {
        valid_ = false;
        return;
    }
    if (!GetConsoleMode(hStdin, &old_mode_)) {
        valid_ = false;
        return;
    }
    DWORD new_mode = old_mode_ & ~(ENABLE_LINE_INPUT | ENABLE_ECHO_INPUT);
    if (!SetConsoleMode(hStdin, new_mode)) {
        valid_ = false;
        return;
    }
    valid_ = true;
#else
    if (!isatty(STDIN_FILENO)) {
        valid_ = false;
        return;
    }
    if (tcgetattr(STDIN_FILENO, &old_termios_) < 0) {
        valid_ = false;
        return;
    }
    struct termios raw = old_termios_;
    raw.c_lflag &= ~(ICANON | ECHO);
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 0;
    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) < 0) {
        valid_ = false;
        return;
    }
    valid_ = true;
#endif
}

RawMode::~RawMode() {
    if (valid_) {
#ifdef _WIN32
        HANDLE hStdin = GetStdHandle(STD_INPUT_HANDLE);
        SetConsoleMode(hStdin, old_mode_);
#else
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &old_termios_);
#endif
    }
}

bool RawMode::is_valid() const {
    return valid_;
}

// 光标控制函数
void hide_cursor() {
    std::cout << "\033[?25l" << std::flush;
}

void show_cursor() {
    std::cout << "\033[?25h" << std::flush;
}

void save_cursor() {
    std::cout << "\033[s" << std::flush;
}

void restore_cursor() {
    std::cout << "\033[u" << std::flush;
}

void move_up(int lines) {
    if (lines > 0) {
        std::cout << "\033[" << lines << "A" << std::flush;
    }
}

void move_down(int lines) {
    if (lines > 0) {
        std::cout << "\033[" << lines << "B" << std::flush;
    }
}

void move_to_column(int col) {
    std::cout << "\033[" << col << "G" << std::flush;
}

void clear_line() {
    std::cout << "\033[2K" << std::flush;
}

int read_char_nonblocking() {
#ifdef _WIN32
    if (_kbhit()) {
        return _getch();
    }
    return -1;
#else
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(STDIN_FILENO, &fds);
    
    struct timeval tv;
    tv.tv_sec = 0;
    tv.tv_usec = 0;
    
    if (select(STDIN_FILENO + 1, &fds, nullptr, nullptr, &tv) > 0) {
        char c;
        if (read(STDIN_FILENO, &c, 1) == 1) {
            return static_cast<unsigned char>(c);
        }
    }
    return -1;
#endif
}

bool is_apple_terminal() {
#ifdef __APPLE__
    const char* term_program = std::getenv("TERM_PROGRAM");
    return term_program && std::string(term_program) == "Apple_Terminal";
#else
    return false;
#endif
}

bool supports_raw_mode() {
#ifdef _WIN32
    HANDLE hStdin = GetStdHandle(STD_INPUT_HANDLE);
    return hStdin != INVALID_HANDLE_VALUE;
#else
    return isatty(STDIN_FILENO);
#endif
}

void setup_signal_handler(std::function<void()> cleanup) {
    g_cleanup_handler = std::move(cleanup);
    std::signal(SIGINT, signal_handler);
#ifndef _WIN32
    std::signal(SIGTERM, signal_handler);
#endif
}

} // namespace breathe::terminal
