#pragma once
#include <Windows.h>
#include <Xinput.h>
#include <functional>
#include <string>
#include <vector>
#include <atomic>
#include <thread>
#include "../ext/imgui.h"
#include "../features/quartaback_aimbot/quartaback_aimbot.h"

#pragma comment(lib, "Xinput.lib")

namespace keybinds
{
     
     
     
    enum GamepadVK : int
    {
        GP_DPAD_UP = 0x1000,
        GP_DPAD_DOWN = 0x1001,
        GP_DPAD_LEFT = 0x1002,
        GP_DPAD_RIGHT = 0x1003,
        GP_START = 0x1004,
        GP_BACK = 0x1005,
        GP_LTHUMB = 0x1006,    
        GP_RTHUMB = 0x1007,    
        GP_LB = 0x1008,
        GP_RB = 0x1009,
        GP_A = 0x100A,
        GP_B = 0x100B,
        GP_X = 0x100C,
        GP_Y = 0x100D,
        GP_LT = 0x100E,    
        GP_RT = 0x100F,    
        GP_LSTICK_UP = 0x1010,
        GP_LSTICK_DOWN = 0x1011,
        GP_LSTICK_LEFT = 0x1012,
        GP_LSTICK_RIGHT = 0x1013,
        GP_RSTICK_UP = 0x1014,
        GP_RSTICK_DOWN = 0x1015,
        GP_RSTICK_LEFT = 0x1016,
        GP_RSTICK_RIGHT = 0x1017,
    };

    inline bool IsGamepadVK(int vk) { return vk >= 0x1000 && vk <= 0x10FF; }

     
    constexpr BYTE  kTriggerThreshold = 64;     
    constexpr SHORT kStickThreshold = 12000;  

     
     
     
    enum class BindType { Toggle, Callback };

    struct Keybind
    {
        std::string           label;
        int                   key = 0;
        BindType              type = BindType::Toggle;

        bool* target = nullptr;
        std::function<void()> callback;
        std::string           tab = "General";

        volatile bool         wasDown = false;
        bool                  listening = false;
        bool                  hidden = false;
    };

    inline std::vector<Keybind> binds;

     
     
     
    inline void FireBind(Keybind& bind, bool isDown)
    {
        if (isDown && !bind.wasDown)
        {
            if (bind.type == BindType::Toggle && bind.target)
                *bind.target = !*bind.target;
            else if (bind.type == BindType::Callback && bind.callback)
                bind.callback();
        }
        bind.wasDown = isDown;
    }

     
     
     
    namespace detail
    {
        inline HHOOK       g_kbHook = nullptr;
        inline HHOOK       g_mouseHook = nullptr;
        inline std::thread g_pumpThread;
        inline DWORD       g_pumpTid = 0;

        inline int MouseWParamToVK(WPARAM wParam, LPARAM lParam)
        {
            switch (wParam)
            {
            case WM_LBUTTONDOWN:
            case WM_LBUTTONUP:   return VK_LBUTTON;
            case WM_RBUTTONDOWN:
            case WM_RBUTTONUP:   return VK_RBUTTON;
            case WM_MBUTTONDOWN:
            case WM_MBUTTONUP:   return VK_MBUTTON;
            case WM_XBUTTONDOWN:
            case WM_XBUTTONUP:
            {
                auto* ms = reinterpret_cast<MSLLHOOKSTRUCT*>(lParam);
                WORD  btn = HIWORD(ms->mouseData);
                return (btn == XBUTTON1) ? VK_XBUTTON1 : VK_XBUTTON2;
            }
            default: return 0;
            }
        }

        inline bool IsMouseDown(WPARAM wParam)
        {
            return wParam == WM_LBUTTONDOWN
                || wParam == WM_RBUTTONDOWN
                || wParam == WM_MBUTTONDOWN
                || wParam == WM_XBUTTONDOWN;
        }

        inline LRESULT CALLBACK LowLevelKeyboardProc(int nCode, WPARAM wParam, LPARAM lParam)
        {
            if (nCode == HC_ACTION)
            {
                auto* ks = reinterpret_cast<KBDLLHOOKSTRUCT*>(lParam);
                int   vk = static_cast<int>(ks->vkCode);
                bool  isDown = (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN);
                bool  isUp = (wParam == WM_KEYUP || wParam == WM_SYSKEYUP);

                if (isDown || isUp)
                {
                    for (auto& bind : binds)
                    {
                        if (bind.listening || bind.key == 0 || bind.key != vk) continue;
                        FireBind(bind, isDown);
                    }
                }
            }
            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        }

        inline LRESULT CALLBACK LowLevelMouseProc(int nCode, WPARAM wParam, LPARAM lParam)
        {
            if (nCode == HC_ACTION)
            {
                int  vk = MouseWParamToVK(wParam, lParam);
                bool isDown = IsMouseDown(wParam);

                if (vk != 0)
                {
                    for (auto& bind : binds)
                    {
                        if (bind.listening || bind.key == 0 || bind.key != vk) continue;
                        FireBind(bind, isDown);
                    }
                }
            }
            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        }

        inline void PumpThreadProc()
        {
            g_pumpTid = GetCurrentThreadId();

            g_kbHook = SetWindowsHookExA(
                WH_KEYBOARD_LL, LowLevelKeyboardProc,
                GetModuleHandleA(nullptr), 0);

            g_mouseHook = SetWindowsHookExA(
                WH_MOUSE_LL, LowLevelMouseProc,
                GetModuleHandleA(nullptr), 0);

            MSG msg;
            while (GetMessageA(&msg, nullptr, 0, 0) > 0)
            {
                TranslateMessage(&msg);
                DispatchMessageA(&msg);
            }

            if (g_kbHook) { UnhookWindowsHookEx(g_kbHook);    g_kbHook = nullptr; }
            if (g_mouseHook) { UnhookWindowsHookEx(g_mouseHook); g_mouseHook = nullptr; }
        }
    }  

     
     
     
    namespace gamepad
    {
        inline int      g_controllerIndex = -1;
        inline bool     g_enabled = true;
        inline uint32_t g_downMask = 0;

        inline bool IsConnected(int idx)
        {
            XINPUT_STATE st{};
            return XInputGetState(static_cast<DWORD>(idx), &st) == ERROR_SUCCESS;
        }

        inline void FindController()
        {
            for (int i = 0; i < XUSER_MAX_COUNT; ++i)
            {
                if (IsConnected(i)) { g_controllerIndex = i; return; }
            }
            g_controllerIndex = -1;
        }

        inline uint32_t StateToBitMask(const XINPUT_STATE& s)
        {
            uint32_t    mask = 0;
            const WORD  btn = s.Gamepad.wButtons;
            const auto& gp = s.Gamepad;

            auto set = [&](GamepadVK vk) { mask |= (1u << (vk - 0x1000)); };

            if (btn & XINPUT_GAMEPAD_DPAD_UP)        set(GP_DPAD_UP);
            if (btn & XINPUT_GAMEPAD_DPAD_DOWN)      set(GP_DPAD_DOWN);
            if (btn & XINPUT_GAMEPAD_DPAD_LEFT)      set(GP_DPAD_LEFT);
            if (btn & XINPUT_GAMEPAD_DPAD_RIGHT)     set(GP_DPAD_RIGHT);
            if (btn & XINPUT_GAMEPAD_START)          set(GP_START);
            if (btn & XINPUT_GAMEPAD_BACK)           set(GP_BACK);
            if (btn & XINPUT_GAMEPAD_LEFT_THUMB)     set(GP_LTHUMB);
            if (btn & XINPUT_GAMEPAD_RIGHT_THUMB)    set(GP_RTHUMB);
            if (btn & XINPUT_GAMEPAD_LEFT_SHOULDER)  set(GP_LB);
            if (btn & XINPUT_GAMEPAD_RIGHT_SHOULDER) set(GP_RB);
            if (btn & XINPUT_GAMEPAD_A)              set(GP_A);
            if (btn & XINPUT_GAMEPAD_B)              set(GP_B);
            if (btn & XINPUT_GAMEPAD_X)              set(GP_X);
            if (btn & XINPUT_GAMEPAD_Y)              set(GP_Y);

            if (gp.bLeftTrigger > kTriggerThreshold) set(GP_LT);
            if (gp.bRightTrigger > kTriggerThreshold) set(GP_RT);

            if (gp.sThumbLY > kStickThreshold)  set(GP_LSTICK_UP);
            if (gp.sThumbLY < -kStickThreshold)  set(GP_LSTICK_DOWN);
            if (gp.sThumbLX < -kStickThreshold)  set(GP_LSTICK_LEFT);
            if (gp.sThumbLX > kStickThreshold)  set(GP_LSTICK_RIGHT);

            if (gp.sThumbRY > kStickThreshold)  set(GP_RSTICK_UP);
            if (gp.sThumbRY < -kStickThreshold)  set(GP_RSTICK_DOWN);
            if (gp.sThumbRX < -kStickThreshold)  set(GP_RSTICK_LEFT);
            if (gp.sThumbRX > kStickThreshold)  set(GP_RSTICK_RIGHT);

            return mask;
        }

         
        inline void Poll()
        {
            if (!g_enabled) return;

             
            if (g_controllerIndex < 0)
            {
                FindController();
                g_downMask = 0;
                if (g_controllerIndex < 0) return;
            }


            XINPUT_STATE state{};
             
            if (XInputGetState(static_cast<DWORD>(g_controllerIndex), &state) != ERROR_SUCCESS)
            {
                g_controllerIndex = -1;
                g_downMask = 0;
                return;
            }



            uint32_t newMask = StateToBitMask(state);
            uint32_t diff = newMask ^ g_downMask;

            for (int bit = 0; bit < 24; ++bit)
            {
                if (!(diff & (1u << bit))) continue;

                int  vk = 0x1000 + bit;
                bool isDown = (newMask & (1u << bit)) != 0;

                 
                for (auto& bind : binds)
                {
                    if (bind.listening || bind.key == 0 || bind.key != vk) continue;
                    FireBind(bind, isDown);
                }

                 
                if (isDown)
                {
                    for (auto& bind : binds)
                    {
                        if (!bind.listening) continue;
                        bind.key = vk;
                        bind.listening = false;
                        bind.wasDown = true;
                    }
                }
            }

            g_downMask = newMask;
        }

        inline bool IsDown(int gpVK)
        {
            if (!IsGamepadVK(gpVK)) return false;
            return (g_downMask & (1u << (gpVK - 0x1000))) != 0;
        }
    }  

     
     
     
    inline PVOID g_vehHandle = nullptr;

    inline LONG CALLBACK VehHandler(EXCEPTION_POINTERS* ep)
    {
        const DWORD code = ep->ExceptionRecord->ExceptionCode;

        if (code == EXCEPTION_BREAKPOINT || code == EXCEPTION_SINGLE_STEP)
        {
            if (IsDebuggerPresent())
            {
                if (detail::g_kbHook) { UnhookWindowsHookEx(detail::g_kbHook);    detail::g_kbHook = nullptr; }
                if (detail::g_mouseHook) { UnhookWindowsHookEx(detail::g_mouseHook); detail::g_mouseHook = nullptr; }
            }
            return EXCEPTION_CONTINUE_SEARCH;
        }

        if (detail::g_kbHook) { UnhookWindowsHookEx(detail::g_kbHook);    detail::g_kbHook = nullptr; }
        if (detail::g_mouseHook) { UnhookWindowsHookEx(detail::g_mouseHook); detail::g_mouseHook = nullptr; }
        return EXCEPTION_CONTINUE_SEARCH;
    }

     
     
     
    inline void Install()
    {
        if (IsDebuggerPresent())
            g_vehHandle = AddVectoredExceptionHandler(1, VehHandler);

        std::set_terminate([]()
            {
                if (detail::g_kbHook) { UnhookWindowsHookEx(detail::g_kbHook);    detail::g_kbHook = nullptr; }
                if (detail::g_mouseHook) { UnhookWindowsHookEx(detail::g_mouseHook); detail::g_mouseHook = nullptr; }
                std::abort();
            });

        std::atexit([]()
            {
                if (detail::g_kbHook) { UnhookWindowsHookEx(detail::g_kbHook);    detail::g_kbHook = nullptr; }
                if (detail::g_mouseHook) { UnhookWindowsHookEx(detail::g_mouseHook); detail::g_mouseHook = nullptr; }
            });

        gamepad::FindController();
        std::cout << "[KEYBINDS] Installed PumpThread" << std::endl;
        detail::g_pumpThread = std::thread(detail::PumpThreadProc);
    }

    inline void Uninstall()
    {
        if (detail::g_pumpTid)
            PostThreadMessageA(detail::g_pumpTid, WM_QUIT, 0, 0);

        if (detail::g_pumpThread.joinable())
            detail::g_pumpThread.join();

        detail::g_pumpTid = 0;
        detail::g_pumpThread = std::thread();
    }

     
     
     
    inline void AddToggle(const std::string& label, int defaultKey,
        bool* target, const std::string& tab = "General")
    {
        Keybind b;
        b.label = label;
        b.key = defaultKey;
        b.type = BindType::Toggle;
        b.target = target;
        b.tab = tab;
        binds.push_back(std::move(b));
    }

    inline void AddCallback(const std::string& label, int defaultKey,
        std::function<void()> fn,
        bool hidden = false,
        const std::string& tab = "General")
    {
        Keybind b;
        b.label = label;
        b.key = defaultKey;
        b.type = BindType::Callback;
        b.callback = std::move(fn);
        b.tab = tab;
        b.hidden = hidden;
        binds.push_back(std::move(b));
    }
     
    inline void Poll()
    {
        gamepad::Poll();
    }

     
     
     
    inline std::string KeyName(int vk)
    {
        if (vk == 0) return "None";

        switch (vk)
        {
        case GP_DPAD_UP:      return "[GP] D-Up";
        case GP_DPAD_DOWN:    return "[GP] D-Down";
        case GP_DPAD_LEFT:    return "[GP] D-Left";
        case GP_DPAD_RIGHT:   return "[GP] D-Right";
        case GP_START:        return "[GP] Start";
        case GP_BACK:         return "[GP] Back";
        case GP_LTHUMB:       return "[GP] L3";
        case GP_RTHUMB:       return "[GP] R3";
        case GP_LB:           return "[GP] LB";
        case GP_RB:           return "[GP] RB";
        case GP_A:            return "[GP] A";
        case GP_B:            return "[GP] B";
        case GP_X:            return "[GP] X";
        case GP_Y:            return "[GP] Y";
        case GP_LT:           return "[GP] LT";
        case GP_RT:           return "[GP] RT";
        case GP_LSTICK_UP:    return "[GP] LS-Up";
        case GP_LSTICK_DOWN:  return "[GP] LS-Down";
        case GP_LSTICK_LEFT:  return "[GP] LS-Left";
        case GP_LSTICK_RIGHT: return "[GP] LS-Right";
        case GP_RSTICK_UP:    return "[GP] RS-Up";
        case GP_RSTICK_DOWN:  return "[GP] RS-Down";
        case GP_RSTICK_LEFT:  return "[GP] RS-Left";
        case GP_RSTICK_RIGHT: return "[GP] RS-Right";
        case VK_LBUTTON:      return "LMB";
        case VK_RBUTTON:      return "RMB";
        case VK_MBUTTON:      return "MMB";
        case VK_XBUTTON1:     return "MB4";
        case VK_XBUTTON2:     return "MB5";
        default: break;
        }

        char buf[64] = {};
        UINT sc = MapVirtualKeyA(vk, MAPVK_VK_TO_VSC);
        if (vk == VK_LEFT || vk == VK_RIGHT || vk == VK_UP || vk == VK_DOWN ||
            vk == VK_INSERT || vk == VK_DELETE || vk == VK_HOME || vk == VK_END ||
            vk == VK_PRIOR || vk == VK_NEXT)
            sc |= 0x100;

        GetKeyNameTextA(sc << 16, buf, sizeof(buf));
        if (buf[0]) return buf;

        return "VK(" + std::to_string(vk) + ")";
    }

     
     
     
    inline void RenderTab()
    {
        using namespace ImGui;

         
        {
            bool connected = (gamepad::g_controllerIndex >= 0);
            if (connected)
                TextColored(ImVec4(0.2f, 1.f, 0.4f, 1.f),
                    "Gamepad: Controller %d connected", gamepad::g_controllerIndex + 1);
            else
                TextDisabled("Gamepad: No controller detected");

            SameLine();
            Checkbox("##gpEnabled", &gamepad::g_enabled);
            if (IsItemHovered())
                SetTooltip("Enable / disable gamepad input for keybinds");

            Separator();
            Spacing();
        }

         
        std::vector<std::string> tabNames;
        for (auto& bind : binds)
        {
            if (bind.hidden) continue;
            bool found = false;
            for (auto& t : tabNames)
                if (t == bind.tab) { found = true; break; }
            if (!found)
                tabNames.push_back(bind.tab);
        }

         
        if (BeginTabBar("##keybind_tabs"))
        {
            for (auto& tabName : tabNames)
            {
                if (!BeginTabItem(tabName.c_str())) continue;

                Spacing();

                for (auto& bind : binds)
                {
                    if (bind.hidden || bind.tab != tabName) continue;

                     
                    const char* typeTag = (bind.type == BindType::Toggle) ? "[T]" : "[C]";
                    TextDisabled("%s", typeTag);
                    if (IsItemHovered())
                        SetTooltip(bind.type == BindType::Toggle
                            ? "Toggle \xe2\x80\x94 flips a setting on each press"
                            : "Callback \xe2\x80\x94 fires an action on each press");
                    SameLine();

                    Text("%s", bind.label.c_str());
                    SameLine(200.f);

                    bool wasListening = bind.listening;

                    char btnLabel[64];
                    if (wasListening)
                        snprintf(btnLabel, sizeof(btnLabel), "[Press any input...]##kbl%s",
                            bind.label.c_str());
                    else
                        snprintf(btnLabel, sizeof(btnLabel), "  %-14s##kb%s",
                            KeyName(bind.key).c_str(), bind.label.c_str());

                    if (wasListening)
                        PushStyleColor(ImGuiCol_Button, GetStyleColorVec4(ImGuiCol_ButtonActive));

                    if (Button(btnLabel, ImVec2(175.f, 0.f)))
                    {
                        for (auto& b : binds) b.listening = false;
                        bind.listening = true;
                    }

                    if (wasListening)
                    {
                        PopStyleColor();

                         
                        if (IsWindowFocused(ImGuiFocusedFlags_RootAndChildWindows))
                        {
                            for (int v = 1; v < 256; ++v)
                            {
                                if (!(GetAsyncKeyState(v) & 0x8000)) continue;
                                bind.key = (v == VK_ESCAPE) ? 0 : v;
                                bind.listening = false;
                                bind.wasDown = true;
                                break;
                            }
                        }

                         
                        if (bind.listening && gamepad::g_enabled)
                        {
                            for (int bit = 0; bit < 24; ++bit)
                            {
                                if (!(gamepad::g_downMask & (1u << bit))) continue;
                                bind.key = 0x1000 + bit;
                                bind.listening = false;
                                bind.wasDown = true;
                                break;
                            }
                        }
                    }

                    SameLine();
                    PushID(&bind);
                    if (SmallButton("X"))
                    {
                        bind.key = 0;
                        bind.listening = false;
                    }
                    PopID();
                }

                Spacing();
                EndTabItem();
            }

            EndTabBar();
        }
    }
}  