#include <engine/engine.hpp>
#include <queue>

#if defined(__EMSCRIPTEN__)
    #include <emscripten.h>
#elif defined(SUNSHINE_POSIX)
    #include <termios.h>
    #include <unistd.h>
    #include <sys/select.h>
    #include <sys/time.h>
#elif defined(SUNSHINE_WINDOWS)
    #include <conio.h>
#endif

#define CURSOR_SAVE          "\033[s"
#define CLEAR_LINE           "\033[2K"
#define RESET_COLOR          "\033[0m"
#define COLOR_YELLOW         "\033[33m"
#define COLOR_RED            "\033[31m"
#define COLOR_CYAN           "\033[36m"

#if defined(__EMSCRIPTEN__)
static std::queue<std::string> g_web_command_queue;

extern "C" {
    // From devtools:
    //   Module.ccall('sunshine_run_command', null, ['string'], ['loadScene menu'])
    EMSCRIPTEN_KEEPALIVE
    void sunshine_run_command(const char* line) {
        if (line && *line) g_web_command_queue.push(line);
    }
}

// level: 0 = debug, 1 = info, 2 = warning, 3 = error
static void WebConsoleLog(int level, const std::string& text) {
    EM_ASM({
        const msg = UTF8ToString($1);
        switch ($0) {
            case 0:  console.debug(msg); break;
            case 1:  console.info(msg);  break;
            case 2:  console.warn(msg);  break;
            default: console.error(msg); break;
        }
    }, level, text.c_str());
}
#endif

void ConsoleEngine::Init(Engine* engine) {
    #if defined(__EMSCRIPTEN__)
        WebConsoleLog(1, "SunShine console ready. Run commands with: "
                         "Module.ccall('sunshine_run_command', null, ['string'], ['yourCommand'])");
    #else
        #if defined(SUNSHINE_POSIX)
            SetTerminalRawMode(true);
        #endif
        std::cout << "> " << std::flush;
    #endif
}

void ConsoleEngine::Shutdown() {
    #if defined(SUNSHINE_POSIX) && !defined(__EMSCRIPTEN__)
        SetTerminalRawMode(false);
    #endif
}

void ConsoleEngine::RegisterCommand(const std::string& name, CommandHandler handler) {
    commands[name] = handler;
}

void ConsoleEngine::DebugLog(const std::string& message)   { PrintLogLine("SunShine Debug: ", message); }
void ConsoleEngine::InfoLog(const std::string& message)    { PrintLogLine("SunShine Info: ", message, COLOR_CYAN); }
void ConsoleEngine::WarningLog(const std::string& message) { PrintLogLine("SunShine Warning: ", message, COLOR_YELLOW); }
void ConsoleEngine::ErrorLog(const std::string& message)   { PrintLogLine("SunShine Error: ", message, COLOR_RED); }

void ConsoleEngine::UpdateConsoleInput(){
    #if defined(__EMSCRIPTEN__)
        while (!g_web_command_queue.empty()) {
            std::string line = std::move(g_web_command_queue.front());
            g_web_command_queue.pop();

            if (history.empty() || history.back() != line) {
                history.push_back(line);
            }
            history_pos = history.size();
            ExecuteConsoleCommand(line);
        }
        return;
    #else
    bool has_key = false;

    #if defined(SUNSHINE_WINDOWS)
        has_key = _kbhit();
    #elif defined(SUNSHINE_POSIX)
        has_key = POSIX_kbhit();
    #endif

    if (!has_key) return;

    char c = 0;
    #if defined(SUNSHINE_WINDOWS)
        c = _getch();
    #elif defined(SUNSHINE_POSIX)
        read(STDIN_FILENO, &c, 1);
    #endif

    #if defined(SUNSHINE_POSIX)
        if (c == 27){
            if (POSIX_kbhit()){
                char b1 = 0, b2 = 0;
                read(STDIN_FILENO, &b1, 1);
                if (b1 == '[' && POSIX_kbhit()){
                    read(STDIN_FILENO, &b2, 1);
                    if (b2 == 'A') HistoryUp();
                    else if (b2 == 'B') HistoryDown();
                }
            }
            return;
        }
    #elif defined(SUNSHINE_WINDOWS)
        if (c == 0 || c == static_cast<char>(224)){
            char k = _getch();
            if (k == 72) HistoryUp();
            else if (k == 80) HistoryDown();
            return;
        }
    #endif

    if (c == '\n' || c == '\r'){
        if (!current_input_buffer.empty()){
            if (history.empty() || history.back() != current_input_buffer){
                history.push_back(current_input_buffer);
            }
            history_pos = history.size();
            history_draft.clear();

            std::cout << "\r" << CLEAR_LINE << std::flush;
            ExecuteConsoleCommand(current_input_buffer);
            current_input_buffer = "";
        }
        std::cout << "\r" << CLEAR_LINE << "> " << std::flush;
    }
    else if (c == 8 || c == 127){
        if (!current_input_buffer.empty()){
            current_input_buffer.pop_back();
            std::cout << "\b \b" << std::flush;
        }
    }
    else if (c >= 32 && c <= 126){
        current_input_buffer += c;
        std::cout << c << std::flush;
    }
    #endif
}

void ConsoleEngine::PrintLogLine(const std::string& prefix, const std::string& message, const std::string& color_code) {
    #if defined(__EMSCRIPTEN__)
        int level = 0;
        if      (prefix.find("Info")    != std::string::npos) level = 1;
        else if (prefix.find("Warning") != std::string::npos) level = 2;
        else if (prefix.find("Error")   != std::string::npos) level = 3;
        WebConsoleLog(level, prefix + message);
    #else
        std::cout << "\r" << CLEAR_LINE;
        std::cout << color_code << prefix << message << RESET_COLOR << "\n";
        std::cout << "> " << current_input_buffer;
        std::cout << CURSOR_SAVE;
        std::cout.flush();
    #endif
}

void ConsoleEngine::ExecuteConsoleCommand(const std::string& full_line) {
    std::stringstream ss(full_line);
    std::string command_name;
    ss >> command_name;

    std::vector<std::string> args;
    std::string arg;
    while (ss >> arg){
        args.push_back(arg);
    }

    auto it = commands.find(command_name);
    if (it != commands.end()){
        it->second(args);
    } else{
        ErrorLog("Unknown command: " + command_name);
    }
}

void ConsoleEngine::RedrawInput(){
    #if !defined(__EMSCRIPTEN__)
        std::cout << "\r" << CLEAR_LINE << "> " << current_input_buffer << std::flush;
    #endif
}

void ConsoleEngine::HistoryUp(){
    if (history.empty() || history_pos == 0) return;
    if (history_pos == history.size()) history_draft = current_input_buffer;
    current_input_buffer = history[--history_pos];
    RedrawInput();
}

void ConsoleEngine::HistoryDown(){
    if (history_pos >= history.size()) return;
    ++history_pos;
    current_input_buffer = (history_pos == history.size()) ? history_draft : history[history_pos];
    RedrawInput();
}

#if defined(SUNSHINE_POSIX) && !defined(__EMSCRIPTEN__)
    void ConsoleEngine::SetTerminalRawMode(bool enable){
        static struct termios oldt, newt;
        if (enable){
            tcgetattr(STDIN_FILENO, &oldt);
            newt = oldt;
            newt.c_lflag &= ~(ICANON | ECHO);
            tcsetattr(STDIN_FILENO, TCSANOW, &newt);
        } else {
            tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        }
    }

    bool ConsoleEngine::POSIX_kbhit(){
        struct timeval tv = {0L, 0L};
        fd_set fds;
        FD_ZERO(&fds);
        FD_SET(STDIN_FILENO, &fds);
        return select(STDIN_FILENO + 1, &fds, NULL, NULL, &tv) > 0;
    }
#endif