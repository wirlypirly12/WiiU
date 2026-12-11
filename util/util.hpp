#pragma once
#include <Windows.h>
#include <fstream>
#include <string>

static std::ostringstream g_ConsoleHistory;

 
class TeeStreambuf : public std::streambuf
{
public:
    TeeStreambuf(std::streambuf* live, std::ostringstream& history)
        : m_Live(live), m_History(history) {
    }

protected:
    int overflow(int c) override
    {
        if (c == EOF) return !EOF;

         
        if (m_Live) m_Live->sputc(c);

         
        m_History.put(static_cast<char>(c));

        return c;
    }

    std::streamsize xsputn(const char* s, std::streamsize n) override
    {
        if (m_Live) m_Live->sputn(s, n);
        m_History.write(s, n);
        return n;
    }

private:
    std::streambuf* m_Live;
    std::ostringstream& m_History;
};

static TeeStreambuf* g_TeeCout = nullptr;
static TeeStreambuf* g_TeeCerr = nullptr;
static std::streambuf* g_OldCout = nullptr;
static std::streambuf* g_OldCerr = nullptr;

namespace Util {
    inline void MouseMoveRelative(int X, int Y) {
        INPUT Input = { 0 };
        Input.type = INPUT_MOUSE;
        Input.mi.dwFlags = MOUSEEVENTF_MOVE;
        Input.mi.dx = X;
        Input.mi.dy = Y;
        SendInput(1, &Input, sizeof(INPUT));
    }

    inline void KeyDown(WORD vk) {
        INPUT input{};
        input.type = INPUT_KEYBOARD;
        input.ki.wScan = MapVirtualKey(vk, MAPVK_VK_TO_VSC);
        input.ki.dwFlags = KEYEVENTF_SCANCODE;
        SendInput(1, &input, sizeof(INPUT));
    }
    inline void KeyUp(WORD vk) {
        INPUT input{};
        input.type = INPUT_KEYBOARD;
        input.ki.wScan = MapVirtualKey(vk, MAPVK_VK_TO_VSC);
        input.ki.dwFlags = KEYEVENTF_SCANCODE | KEYEVENTF_KEYUP;
        SendInput(1, &input, sizeof(INPUT));
    }
    inline void HoldKey(WORD vk, bool down) {
        if (down) {
            KeyDown(vk);
        }
        else if (!down) {
            KeyUp(vk);
        }
    }

    inline void CreateConsole()
    {
        if (!AllocConsole()) return;

        FILE* f;
        freopen_s(&f, "CONOUT$", "w", stdout);
        freopen_s(&f, "CONOUT$", "w", stderr);
        freopen_s(&f, "CONIN$", "r", stdin);

        std::ios::sync_with_stdio(true);
        std::cout.clear();
        std::cerr.clear();
        std::cin.clear();

        SetConsoleTitle(L"Desktop Windows Manager");

         
        g_OldCout = std::cout.rdbuf();
        g_OldCerr = std::cerr.rdbuf();

        g_TeeCout = new TeeStreambuf(g_OldCout, g_ConsoleHistory);
        g_TeeCerr = new TeeStreambuf(g_OldCerr, g_ConsoleHistory);

        std::cout.rdbuf(g_TeeCout);
        std::cerr.rdbuf(g_TeeCerr);

         
        if (!g_ConsoleHistory.str().empty())
        {
            HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
            const std::string& hist = g_ConsoleHistory.str();
            DWORD written;
            WriteConsoleA(hOut, hist.c_str(), static_cast<DWORD>(hist.size()), &written, nullptr);
        }
    }

    inline void DestroyConsole()
    {
        std::cout.flush();
        std::cerr.flush();

         
        if (g_OldCout) std::cout.rdbuf(g_OldCout);
        if (g_OldCerr) std::cerr.rdbuf(g_OldCerr);

        delete g_TeeCout; g_TeeCout = nullptr;
        delete g_TeeCerr; g_TeeCerr = nullptr;

        FILE* f;
        freopen_s(&f, "NUL", "w", stdout);
        freopen_s(&f, "NUL", "w", stderr);
        freopen_s(&f, "NUL", "r", stdin);

        FreeConsole();
    }


    inline void HoldMouseButton(int button, bool down) {
        INPUT input{};
        input.type = INPUT_MOUSE;
        switch (button) {
        case VK_LBUTTON:
            input.mi.dwFlags = down ? MOUSEEVENTF_LEFTDOWN : MOUSEEVENTF_LEFTUP;
            break;
        case VK_RBUTTON:
            input.mi.dwFlags = down ? MOUSEEVENTF_RIGHTDOWN : MOUSEEVENTF_RIGHTUP;
            break;
        case VK_MBUTTON:
            input.mi.dwFlags = down ? MOUSEEVENTF_MIDDLEDOWN : MOUSEEVENTF_MIDDLEUP;
            break;
        default:
            return;
        }
        SendInput(1, &input, sizeof(INPUT));
    }
    inline void StopMovement() {
        HoldKey('W', false);
        HoldKey('A', false);
        HoldKey('S', false);
        HoldKey('D', false);
    }
}