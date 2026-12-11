#define WIN32_LEAN_AND_MEAN

#include "renderer.h"
#include "../features/globals.h"
#include "../features/wiiconnect24/wiiconnect.h"
#include "fonts/cascadia_code.h"

#include <chrono>
#include <thread>
#include <dwmapi.h>

#pragma comment(lib, "dwmapi.lib")
#include <windowsx.h>
#include "../ext/imgui_internal.h"
#include "configs/config.h"


ImVec2 g_MenuPos{};
ImVec2 g_MenuSize{};

namespace ui {

	 
	static constexpr ImVec4 kBg = { 0.055f, 0.059f, 0.078f, 1.f };  
	static constexpr ImVec4 kSurface = { 0.082f, 0.086f, 0.114f, 1.f };  
	static constexpr ImVec4 kPanel = { 0.102f, 0.106f, 0.141f, 1.f };  
	static constexpr ImVec4 kBorder = { 0.160f, 0.165f, 0.220f, 1.f };  
	static constexpr ImVec4 kAccent = { 0.278f, 0.478f, 1.000f, 1.f };  
	static constexpr ImVec4 kAccentDim = { 0.188f, 0.329f, 0.710f, 1.f };  
	static constexpr ImVec4 kText = { 0.890f, 0.898f, 0.929f, 1.f };  
	static constexpr ImVec4 kMuted = { 0.420f, 0.435f, 0.510f, 1.f };  
	static constexpr ImVec4 kGreen = { 0.243f, 0.792f, 0.557f, 1.f };  
	static constexpr ImVec4 kRed = { 0.929f, 0.333f, 0.380f, 1.f };  

	 
	inline void Tooltip(const char* text)
	{
		ImGui::SameLine();
		ImGui::TextColored(kMuted, "(?)");
		if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayShort))
		{
			ImGui::BeginTooltip();
			ImGui::PushTextWrapPos(280.f);
			ImGui::TextColored(kText, "%s", text);
			ImGui::PopTextWrapPos();
			ImGui::EndTooltip();
		}
	}


	inline void TooltipOnHover(const char* text)
	{
		if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayShort))
		{
			ImGui::BeginTooltip();
			ImGui::PushTextWrapPos(280.f);
			ImGui::TextColored(kText, "%s", text);
			ImGui::PopTextWrapPos();
			ImGui::EndTooltip();
		}
	}

	inline void ApplyStyle()
	{
		ImGuiStyle& s = ImGui::GetStyle();

		s.WindowRounding = 10.f;
		s.ChildRounding = 6.f;
		s.FrameRounding = 5.f;
		s.PopupRounding = 6.f;
		s.GrabRounding = 4.f;
		s.TabRounding = 5.f;
		s.ScrollbarRounding = 4.f;

		s.WindowBorderSize = 1.f;
		s.ChildBorderSize = 1.f;
		s.FrameBorderSize = 0.f;
		s.PopupBorderSize = 1.f;

		s.WindowPadding = { 0.f,  0.f };    
		s.FramePadding = { 10.f, 5.f };
		s.ItemSpacing = { 8.f,  7.f };
		s.ItemInnerSpacing = { 6.f,  4.f };
		s.IndentSpacing = 14.f;
		s.ScrollbarSize = 6.f;
		s.GrabMinSize = 8.f;

		ImVec4* c = s.Colors;

		c[ImGuiCol_WindowBg] = kBg;
		c[ImGuiCol_ChildBg] = kPanel;
		c[ImGuiCol_PopupBg] = kSurface;

		c[ImGuiCol_Border] = kBorder;
		c[ImGuiCol_BorderShadow] = { 0,0,0,0 };

		c[ImGuiCol_FrameBg] = kSurface;
		c[ImGuiCol_FrameBgHovered] = { 0.14f, 0.15f, 0.20f, 1.f };
		c[ImGuiCol_FrameBgActive] = { 0.18f, 0.19f, 0.26f, 1.f };

		c[ImGuiCol_TitleBg] = kBg;
		c[ImGuiCol_TitleBgActive] = kBg;
		c[ImGuiCol_TitleBgCollapsed] = kBg;
		c[ImGuiCol_MenuBarBg] = kSurface;

		c[ImGuiCol_ScrollbarBg] = { 0,0,0,0 };
		c[ImGuiCol_ScrollbarGrab] = kBorder;
		c[ImGuiCol_ScrollbarGrabHovered] = kMuted;
		c[ImGuiCol_ScrollbarGrabActive] = kAccent;

		c[ImGuiCol_CheckMark] = kAccent;
		c[ImGuiCol_SliderGrab] = kAccent;
		c[ImGuiCol_SliderGrabActive] = { 0.40f, 0.62f, 1.f, 1.f };

		c[ImGuiCol_Button] = { 0.16f, 0.19f, 0.28f, 1.f };
		c[ImGuiCol_ButtonHovered] = kAccentDim;
		c[ImGuiCol_ButtonActive] = kAccent;

		c[ImGuiCol_Header] = { 0.16f, 0.20f, 0.32f, 1.f };
		c[ImGuiCol_HeaderHovered] = { 0.22f, 0.28f, 0.44f, 1.f };
		c[ImGuiCol_HeaderActive] = kAccentDim;

		c[ImGuiCol_Separator] = kBorder;
		c[ImGuiCol_SeparatorHovered] = kAccent;
		c[ImGuiCol_SeparatorActive] = kAccent;

		c[ImGuiCol_ResizeGrip] = { 0,0,0,0 };
		c[ImGuiCol_ResizeGripHovered] = kBorder;
		c[ImGuiCol_ResizeGripActive] = kAccent;

		c[ImGuiCol_Tab] = { 0,0,0,0 };
		c[ImGuiCol_TabHovered] = { 0.20f, 0.25f, 0.40f, 1.f };
		c[ImGuiCol_TabActive] = kAccent;
		c[ImGuiCol_TabUnfocused] = { 0,0,0,0 };
		c[ImGuiCol_TabUnfocusedActive] = kAccentDim;

		c[ImGuiCol_PlotLines] = kAccent;
		c[ImGuiCol_PlotLinesHovered] = kText;
		c[ImGuiCol_PlotHistogram] = kAccent;
		c[ImGuiCol_PlotHistogramHovered] = kText;

		c[ImGuiCol_TableHeaderBg] = kSurface;
		c[ImGuiCol_TableBorderLight] = kBorder;
		c[ImGuiCol_TableBorderStrong] = kBorder;

		c[ImGuiCol_TextSelectedBg] = { kAccent.x, kAccent.y, kAccent.z, 0.35f };
		c[ImGuiCol_NavHighlight] = kAccent;
		c[ImGuiCol_Text] = kText;
		c[ImGuiCol_TextDisabled] = kMuted;
	}

	 

	 
	inline void SectionHeader(const char* label)
	{
		ImGui::Spacing();
		ImVec2 p = ImGui::GetCursorScreenPos();
		ImGui::GetWindowDrawList()->AddRectFilled(
			p, { p.x + 3.f, p.y + ImGui::GetTextLineHeight() },
			ImGui::ColorConvertFloat4ToU32(kAccent), 2.f);
		ImGui::SetCursorScreenPos({ p.x + 10.f, p.y });
		ImGui::TextColored(kText, "%s", label);
		ImGui::Spacing();
	}

	 
	inline void Divider()
	{
		ImGui::PushStyleColor(ImGuiCol_Separator, kBorder);
		ImGui::Separator();
		ImGui::PopStyleColor();
		ImGui::Spacing();
	}

	 
	inline bool Toggle(const char* label, bool* v)
	{
		bool changed = ImGui::Checkbox(label, v);
		return changed;
	}

	 
	inline void BeginCard(const char* id, ImVec2 size = { 0, 0 })
	{
		ImGui::PushStyleColor(ImGuiCol_ChildBg, kPanel);
		ImGui::PushStyleColor(ImGuiCol_Border, kBorder);
		ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 6.f);
		ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(12.f, 10.f));
		ImGui::BeginChild(id, size, true, ImGuiWindowFlags_NoScrollbar);
	}

	inline void EndCard()
	{
		ImGui::EndChild();
		ImGui::PopStyleVar(2);
		ImGui::PopStyleColor(2);
		ImGui::Spacing();
	}

	 
	inline bool NavButton(const char* label, bool active, ImVec2 size)
	{
		ImVec4 bg = active ? kAccentDim : ImVec4{ 0,0,0,0 };
		ImVec4 text = active ? kText : kMuted;
		ImVec4 hovBg = active ? kAccentDim : ImVec4{ 0.13f, 0.14f, 0.20f, 1.f };

		ImGui::PushStyleColor(ImGuiCol_Button, bg);
		ImGui::PushStyleColor(ImGuiCol_ButtonHovered, hovBg);
		ImGui::PushStyleColor(ImGuiCol_ButtonActive, kAccentDim);
		ImGui::PushStyleColor(ImGuiCol_Text, text);
		ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 5.f);
		ImGui::PushStyleVar(ImGuiStyleVar_ButtonTextAlign, ImVec2(0.08f, 0.5f));

		bool clicked = ImGui::Button(label, size);

		if (active) {
			 
			ImVec2 p = ImGui::GetItemRectMin();
			ImGui::GetWindowDrawList()->AddRectFilled(
				p, { p.x + 3.f, p.y + ImGui::GetItemRectSize().y },
				ImGui::ColorConvertFloat4ToU32(kAccent), 2.f);
		}

		ImGui::PopStyleVar(2);
		ImGui::PopStyleColor(4);
		return clicked;
	}

}  

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND, UINT, WPARAM, LPARAM);

LRESULT CALLBACK Renderer::window_procedure(HWND window, UINT msg, WPARAM wParam, LPARAM lParam)
{
	if (ImGui_ImplWin32_WndProcHandler(window, msg, wParam, lParam))
		return true;

	 
	switch (msg)
	{
	case WM_SYSCOMMAND:
		if ((wParam & 0xfff0) == SC_KEYMENU)  
			return 0;
		break;

	case WM_DESTROY:
		PostQuitMessage(0);
		return 0;

	case WM_CLOSE:
		return 0;
	}

	 
	return DefWindowProc(window, msg, wParam, lParam);
}

float Renderer::getRefreshRate()
{
	 
	IDXGIFactory* dxgiFactory = nullptr;
	IDXGIAdapter* dxgiAdapter = nullptr;
	IDXGIOutput* dxgiOutput = nullptr;
	DXGI_MODE_DESC modeDesc;

	 
	if (FAILED(CreateDXGIFactory(__uuidof(IDXGIFactory), (void**)(&dxgiFactory))))
		return 60;

	 
	if (FAILED(dxgiFactory->EnumAdapters(0, &dxgiAdapter))) {
		dxgiAdapter->Release();
		return 60;
	}

	 
	 
	 
	if (FAILED(dxgiAdapter->EnumOutputs(0, &dxgiOutput))) {
		dxgiAdapter->Release();
		dxgiFactory->Release();
		return 60;
	}

	 
	UINT numModes = 0;
	if (FAILED(dxgiOutput->GetDisplayModeList(DXGI_FORMAT_R8G8B8A8_UNORM, 0, &numModes, nullptr))) {
		dxgiOutput->Release();
		dxgiAdapter->Release();
		dxgiFactory->Release();
		return 60;
	}

	DXGI_MODE_DESC* displayModeList = new DXGI_MODE_DESC[numModes];
	if (FAILED(dxgiOutput->GetDisplayModeList(DXGI_FORMAT_R8G8B8A8_UNORM, 0, &numModes, displayModeList))) {
		delete[] displayModeList;
		dxgiOutput->Release();
		dxgiAdapter->Release();
		dxgiFactory->Release();
		return 60;
	}

	float refreshRate = 60;
	 
	for (int i = 0; i < numModes; ++i) {
		 
		float hz = static_cast<float>(displayModeList[i].RefreshRate.Numerator) /
			static_cast<float>(displayModeList[i].RefreshRate.Denominator);

		 
		if (hz != 0 && hz >= refreshRate)
			refreshRate = hz;
	}

	delete[] displayModeList;
	dxgiOutput->Release();
	dxgiAdapter->Release();
	dxgiFactory->Release();

	info("rfr: " << refreshRate << "hz");

	return refreshRate;
}

inline ImVec4 HexToImVec4(const std::string& hex) {
	unsigned int r = 255, g = 255, b = 255;
	std::string h = hex;
	if (!h.empty() && h[0] == '#') h = h.substr(1);
	if (h.size() == 6)
		sscanf_s(h.c_str(), "%02x%02x%02x", &r, &g, &b);
	return ImVec4(r / 255.f, g / 255.f, b / 255.f, 1.f);
}

bool Renderer::createDevice()
{
	 
	DXGI_SWAP_CHAIN_DESC sd;
	ZeroMemory(&sd, sizeof(sd));

	 
	sd.BufferCount = 2;

	 
	sd.BufferDesc.Width = 0;
	sd.BufferDesc.Height = 0;

	 
	sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;

	 
	sd.BufferDesc.RefreshRate.Numerator = getRefreshRate();
	sd.BufferDesc.RefreshRate.Denominator = 1;

	 
	sd.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;

	 
	sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;

	sd.OutputWindow = overlay;

	 
	sd.SampleDesc.Count = 1;
	sd.SampleDesc.Quality = 0;

	sd.Windowed = TRUE;
	sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

	 
	D3D_FEATURE_LEVEL featureLevel;
	const D3D_FEATURE_LEVEL featureLevelArray[2] = { D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_0, };

	 
	HRESULT result = D3D11CreateDeviceAndSwapChain(
		nullptr,
		D3D_DRIVER_TYPE_HARDWARE,
		nullptr,
		0U,
		featureLevelArray,
		2,
		D3D11_SDK_VERSION,
		&sd,
		&swap_chain,
		&device,
		&featureLevel,
		&device_context);

	 
	if (result == DXGI_ERROR_UNSUPPORTED) {
		result = D3D11CreateDeviceAndSwapChain(
			nullptr,
			D3D_DRIVER_TYPE_WARP,
			nullptr,
			0U,
			featureLevelArray,
			2, D3D11_SDK_VERSION,
			&sd,
			&swap_chain,
			&device,
			&featureLevel,
			&device_context);

		info("DXGI_ERROR | Created with D3D_DRIVER_TYPE_WARP");
	}

	 
	if (result != S_OK) {
		info("device not okay");
		return false;
	}

	 
	ID3D11Texture2D* back_buffer{ nullptr };
	swap_chain->GetBuffer(0U, IID_PPV_ARGS(&back_buffer));

	 
	if (back_buffer)
	{
		device->CreateRenderTargetView(back_buffer, nullptr, &render_targetview);
		back_buffer->Release();

		info("created device");
		return true;
	}

	info("failed to create device");
	return false;
}

void Renderer::destroyDevice()
{
	 
	if (device)
	{
		device->Release();
		device_context->Release();
		swap_chain->Release();
		render_targetview->Release();

		info("released device");
	}
	else
		info("device not found when exiting.");
}

void Renderer::setupKeybinds()
{
	keybinds::Install();
}

HWND Renderer::getHwnd() const
{
	return this->overlay;
}

void Renderer::createOverlay(const WCHAR* windowName)
{
	 
	 
	wc.cbSize = sizeof(wc);
	wc.style = CS_CLASSDC;
	wc.lpfnWndProc = window_procedure;
	wc.hInstance = GetModuleHandleA(0);
	wc.lpszClassName = L"WiiHub";

	 
	RegisterClassEx(&wc);

	 
	 
	 
	overlay = CreateWindowEx(
		WS_EX_TOPMOST |
		WS_EX_TRANSPARENT |
		WS_EX_LAYERED |
		WS_EX_TOOLWINDOW,
		wc.lpszClassName,
		windowName,
		WS_POPUP,
		0,
		0,
		GetSystemMetrics(SM_CXSCREEN),
		GetSystemMetrics(SM_CYSCREEN),
		NULL,
		NULL,
		wc.hInstance,
		NULL
	);

	if (overlay == NULL)
		info("failed to create overlay");

	 
	SetLayeredWindowAttributes(overlay, RGB(0, 0, 0), BYTE(255), LWA_ALPHA);

	 
	{
		 
		RECT client_area{};
		RECT window_area{};

		 
		GetClientRect(overlay, &client_area);
		GetWindowRect(overlay, &window_area);

		 
		POINT diff{};
		ClientToScreen(overlay, &diff);

		 
		const MARGINS margins{
			window_area.left + (diff.x - window_area.left),
			window_area.top + (diff.y - window_area.top),
			client_area.right,
			client_area.bottom
		};

		 
		DwmExtendFrameIntoClientArea(overlay, &margins);
	}

	 
	ShowWindow(overlay, SW_SHOW);
	UpdateWindow(overlay);


	 
	config::Init();
#define QBA false, "QBA"
#define Physics false, "Physics"

	keybinds::AddToggle("Magnets", VK_F1, &mags::enabled, "Catching");
	keybinds::AddToggle("Ball Path", VK_F2, &ballpath::enabled, "Visuals");
	keybinds::AddToggle("Jump Point", VK_F3, &jumpPoint::enabled, "Visuals");
	keybinds::AddToggle("Quarterback Aimbot", VK_F4, &qba::enabled, "Aimbots");
	keybinds::AddToggle("Block Reach", VK_F5, &blocking::enabled, "Physics");
	keybinds::AddToggle("Kicker Aimbot", VK_F6, &kicking::enabled, "Aimbots");
	keybinds::AddToggle("No Out Of Bounds", VK_F7, &oob::enabled, "Physics");
	keybinds::AddToggle("No Move Restr.", VK_F8, &noRestrictions::enabled, "Physics");
	keybinds::AddToggle("Auto Swat", VK_F9, &autoswat::enabled, "Catching");
	keybinds::AddToggle("Auto Catch", VK_F11, &autocatch::enabled, "Catching");

	keybinds::AddCallback("Lock Target", VK_MBUTTON, [&]() {
		qba::TargetLocked = !qba::TargetLocked;
		}, QBA);

	keybinds::AddCallback("AutoBoostCallbackDNR", VK_SPACE, []()
	{
			if (!autoboost::enabled || !globals::Memory.isFocused())
			{
				return;
			}

			 
			autoboost::boost_pending = true;
	}, true);

	keybinds::AddCallback("Cycle Mode", 0x5A, [&]() {
		qba::next_mode();
		}, QBA);

	keybinds::AddCallback("Throw to Target", 0x51, [&]()
		{
			qba::pending = !qba::pending;
		}, QBA);

	keybinds::AddCallback("Angle Up", 0x56, [&]()
		{
			qba::wanted_angle = std::round(qba::wanted_angle / 5.0f) * 5.0f;
			qba::wanted_angle += 5;
			qba::wanted_angle = std::clamp(qba::wanted_angle, 5.f, 65.f);
		}, QBA);

	keybinds::AddCallback("Angle Down", 0x43, [&]()
		{
			qba::wanted_angle = std::round(qba::wanted_angle / 5.0f) * 5.0f;
			qba::wanted_angle -= 5;
			qba::wanted_angle = std::clamp(qba::wanted_angle, 5.f, 65.f);
		}, QBA);

	for (auto [mode, lead] : qba::leads)
	{
		keybinds::AddCallback(mode + " key", 0, [mode]()   
			{

				qba::set_mode(mode);
			}, QBA);
	}

	keybinds::AddCallback("Quick Teleport", VK_F12, []() {
		quicktp::shouldtp = true;
		}, Physics);

	keybinds::AddCallback("Toggle Menu", VK_INSERT, [this]()
		{
			RenderMenu = !RenderMenu;


			LONG ex = GetWindowLong(overlay, GWL_EXSTYLE);
			if (RenderMenu)
				ex &= ~WS_EX_TRANSPARENT;
			SetWindowLong(overlay, GWL_EXSTYLE, ex);
		}, false, "Menu");
	keybinds::AddCallback("Shutdown", VK_END, [this]()
		{
			this->shouldRun = false;
		}, false, "Menu");

	keybinds::AddCallback("Angle Enhancer", VK_LSHIFT, []()
		{
			angle::last_shift_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
				std::chrono::steady_clock::now().time_since_epoch()
			).count();
		}, true);

	static long long lastjump = 0;

	keybinds::AddCallback("Angle Enhancer JUMP", VK_SPACE, []()
		{
			if (angle::should_angle || !angle::enabled)
			{
				return;
			}

			long long now = std::chrono::duration_cast<std::chrono::milliseconds>(
				std::chrono::steady_clock::now().time_since_epoch()
			).count();

			if (now - lastjump < 3500)
			{
				return;
			}

			if (angle::last_shift_ms != 0 && (now - angle::last_shift_ms) < angle::angle_time)
			{
				angle::last_shift_ms = 0;
				angle::should_angle = true;
			}
		}, true);


	keybinds::AddCallback("Magnets TIMER", VK_LBUTTON, [&]()
		{
			if (!globals::Memory.isFocused())
			{
				return;
			}

			pull_vector::catch_pending = true;
			mags::ShouldCatch = true;

			std::thread([]()
				{
					std::this_thread::sleep_for(std::chrono::seconds(3));
					mags::ShouldCatch = false;
				}).detach();

		}, false);



	keybinds::AddCallback("JP", VK_SPACE, [&]() {
		if (!globals::Memory.isFocused() || !jumppower::enabled)
		{
			return;
		}
		long long now = std::chrono::duration_cast<std::chrono::milliseconds>(
			std::chrono::steady_clock::now().time_since_epoch()
		).count();


		if (!jumppower::ignorejpc && now - lastjump < 3500)
		{
			return;
		}

		if (!jumppower::ignorejpc)
		{
			lastjump = now;
		}
		
		jumppower::pending = true;
		}, true);
	




	info("overlay created");
}

void Renderer::destroyOverlay()
{
	wiiconnect::client.close();
	keybinds::Uninstall();
	DestroyWindow(overlay);
	UnregisterClass(wc.lpszClassName, wc.hInstance);
}

bool Renderer::createImGui()
{
	ImGui::CreateContext();

	ui::ApplyStyle();
	 

	 
	 
	 
	 
	 
	 

	 
	 
	 

	 
	 

	 

	 
	 

	 
	 
	 

	 

	 
	 

	 
	ImGui::GetIO().IniFilename = nullptr;

	ImFont* CascadiaCode = ImGui::GetIO().Fonts->AddFontFromMemoryTTF(
		(void*)CascadiaCode_VariableFont_wght_ttf, CascadiaCode_VariableFont_wght_ttf_len, 18.0f
	);
	this->CascadiaCode = CascadiaCode;

	 
	if (!ImGui_ImplWin32_Init(overlay)) {
		info("failed ImGui_ImplWin32_Init");
		return false;
	}

	 
	if (!ImGui_ImplDX11_Init(device, device_context)) {
		info("failed ImGui_ImplDX11_Init");
		return false;
	}

	info("imgui initialized");
	return true;
}

void Renderer::destroyImGui()
{
	 
	ImGui_ImplDX11_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImGui::DestroyContext();
}



void Renderer::startRender()
{
	 
	MSG msg;
	while (PeekMessage(&msg, nullptr, 0U, 0U, PM_REMOVE)) {
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}

	 
	ImGui_ImplDX11_NewFrame();
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();
}

void Renderer::endRender()
{
	ImGui::Render();

	 
	 

	 
	 


	 
	 
	 
	 
	 

	LONG ex = GetWindowLong(overlay, GWL_EXSTYLE);

	if (!RenderMenu)
		ex |= WS_EX_TRANSPARENT;

	SetWindowLong(overlay, GWL_EXSTYLE, ex);

	static bool clickThrough = true;

	if (RenderMenu)
	{
		POINT p;
		GetCursorPos(&p);

		ImVec2 mouse((float)p.x, (float)p.y);

		bool insideAnyWindow = false;

		ImGuiContext* ctx = ImGui::GetCurrentContext();

		for (ImGuiWindow* window : ctx->Windows)
		{
			if (window->Hidden || !window->WasActive)
				continue;

			ImRect rect(
				window->Pos,
				ImVec2(
					window->Pos.x + window->Size.x,
					window->Pos.y + window->Size.y
				)
			);

			if (rect.Contains(mouse))
			{
				insideAnyWindow = true;
				break;
			}
		}

		bool shouldClickThrough = !insideAnyWindow;

		if (shouldClickThrough != clickThrough)
		{
			clickThrough = shouldClickThrough;

			LONG ex = GetWindowLongPtr(overlay, GWL_EXSTYLE);

			if (clickThrough)
				ex |= WS_EX_TRANSPARENT;
			else
				ex &= ~WS_EX_TRANSPARENT;

			SetWindowLongPtr(overlay, GWL_EXSTYLE, ex);
		}
	}


	 
	float color[4]{ 0, 0, 0, 0 };


	 
	device_context->OMSetRenderTargets(1, &render_targetview, nullptr);
	device_context->ClearRenderTargetView(render_targetview, color);

	 
	ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

	 
	swap_chain->Present(1U, 0U);

	 
	 
}

using namespace ImGui;




void Renderer::render()
{
	keybinds::Poll();

	 
	const float kSidebarW = 148.f;
	const float kWindowW = 725.f;
	const float kWindowH = 590.f;

	ImGui::SetNextWindowSize({ kWindowW, kWindowH }, ImGuiCond_Once);
	ImGui::SetNextWindowBgAlpha(1.f);

	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, { 0.f, 0.f });
	ImGui::Begin("##WiiHub", &RenderMenu,
		ImGuiWindowFlags_NoScrollbar |
		ImGuiWindowFlags_NoScrollWithMouse |
		ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize);
	ImGui::PopStyleVar();

	g_MenuPos = ImGui::GetWindowPos();
	g_MenuSize = ImGui::GetWindowSize();

	 
	{
		ImDrawList* dl = ImGui::GetWindowDrawList();
		ImVec2 wp = ImGui::GetWindowPos();

		 
		dl->AddRectFilledMultiColor(
			wp, { wp.x + kWindowW, wp.y + 36.f },
			IM_COL32(14, 15, 20, 255),
			IM_COL32(14, 15, 20, 255),
			IM_COL32(20, 22, 34, 255),
			IM_COL32(20, 22, 34, 255));

		 
		dl->AddRectFilled(
			{ wp.x, wp.y + 35.f }, { wp.x + kWindowW, wp.y + 36.f },
			ImGui::ColorConvertFloat4ToU32(ui::kBorder));

		 
		ImGui::SetCursorPos({ kSidebarW - 135.f, 8.f });
		ImGui::PushStyleColor(ImGuiCol_Text, ui::kAccent);
		ImGui::Text("WiiU");
		ImGui::PopStyleColor();
	}

	 
	ImGui::SetCursorPos({ 0.f, 36.f });

	 
	ImGui::PushStyleColor(ImGuiCol_ChildBg, ui::kSurface);
	ImGui::PushStyleColor(ImGuiCol_Border, ui::kBorder);
	ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 0.f);
	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, { 0.f, 4.f });
	ImGui::BeginChild("##sidebar", { kSidebarW, kWindowH - 36.f }, true);

	static int page = 0;

	ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, { 0.f, 2.f });
	ImGui::Spacing();

	struct { const char* label; int id; } nav[] = {
		{ "  Catching",   0 },
		{ "  Aimbots",    1 },
		{ "  Visuals",    2 },
		{ "  Defense",    3 },
		{ "  Physics",    4 },
		{ "  Keybinds",   5 },
		{ "  Chat",       6 },
		{ "  Settings",   7 },
	};

	auto ColorSwatch = [](const char* popupId, const char* btnId, float* col4) {
		float sz = ImGui::GetFrameHeight() - 4.f;
		ImGui::SameLine();
		ImGui::Dummy({ 4.f, 0.f });
		ImGui::SameLine();
		ImGui::SetCursorPosY(ImGui::GetCursorPosY() + (ImGui::GetFrameHeight() - sz) * 0.5f);
		if (ImGui::ColorButton(btnId,
			{ col4[0], col4[1], col4[2], col4[3] },
			ImGuiColorEditFlags_NoTooltip, { sz, sz }))
			ImGui::OpenPopup(popupId);
		if (ImGui::BeginPopup(popupId)) {
			ImGui::ColorPicker4("##cp", col4,
				ImGuiColorEditFlags_NoSidePreview | ImGuiColorEditFlags_NoSmallPreview);
			ImGui::EndPopup();
		}
		};

	for (auto& n : nav)
		if (ui::NavButton(n.label, page == n.id, { kSidebarW - 2.f, 34.f }))
			page = n.id;

	ImGui::PopStyleVar();       
	ImGui::EndChild();
	ImGui::PopStyleVar(2);      
	ImGui::PopStyleColor(2);

	 
	ImGui::SameLine(0.f, 0.f);

	ImGui::PushStyleColor(ImGuiCol_ChildBg, ui::kBg);
	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, { 14.f, 12.f });
	ImGui::BeginChild("##content", { kWindowW - kSidebarW, kWindowH - 36.f }, false);

	 
	if (!globals::Memory.initialized())
	{
		if (globals::isSetup) globals::destroy();

		float bW = 120.f, bH = 32.f;
		ImGui::SetCursorPos({
			(kWindowW - kSidebarW - bW) * 0.5f,
			(kWindowH - 36.f - bH) * 0.5f - 16.f });
		ImGui::TextColored(ui::kMuted, "Not attached to game");
		ImGui::SetCursorPos({
			(kWindowW - kSidebarW - bW) * 0.5f,
			(kWindowH - 36.f - bH) * 0.5f + 8.f });
		if (ImGui::Button("Attach", { bW, bH })) {
			if (globals::Memory.attach())
				globals::setup();
		}
		ImGui::EndChild();
		ImGui::PopStyleVar();
		ImGui::PopStyleColor();
		ImGui::End();
		return;
	}

	 
	if (page == 0)
	{
		 
		ui::BeginCard("##magnets", { 0, 190.f });
		ui::SectionHeader("Magnets");
		ui::Toggle("Enable Magnets", &mags::enabled);
		ImGui::SliderFloat("Range##mag", &mags::range, 3.f, 20.f, "%.2f studs");
		ui::Toggle("Visualize Range", &mags::visualize);
		ColorSwatch("##magnetscolor", "##magcolor", mags::color);
		ui::Toggle("Outline##mag", &mags::outline);
		ui::EndCard();

		ui::BeginCard("##magenhancer", { 0, 190.f });
		ui::SectionHeader("Mag Enhancer");
		ui::Toggle("Enable Mag Enhancer", &mag_enhancer::enabled);
		ui::Tooltip("Angle activated magnets, good for legit players");
		ImGui::SliderFloat("Range", &mag_enhancer::activation_distance, 3, 20, "%.1f studs");
		ImGui::SliderFloat("Activation Angle", &mag_enhancer::activation_angle, 1, 90, "%.2f deg");
		ui::Toggle("Visualize Activation Angle", &mag_enhancer::visualize);
		ColorSwatch("##vizactivationcolor", "##poopcool", mag_enhancer::color);
		ui::EndCard();

		ui::BeginCard("##pullvector", { 0, 160.f });
		ui::SectionHeader("Pull Vector");
		ui::Toggle("Enable Pull Vector", &pull_vector::enabled);
		ui::Tooltip("Pulls your player towards the ball, very good for blatant users");
		ImGui::SliderFloat("Range", &pull_vector::activation_distance, 1.f, 40.f, "%.2f studs");
		ImGui::SliderFloat("Pull Speed", &pull_vector::air_speed, 50.f, 150.f, "%.2f");
		ui::EndCard();

		 
		ui::BeginCard("##autocatch", { 0, 160.f });
		ui::SectionHeader("Auto Catch");
		ui::Toggle("Enable Auto Catch", &autocatch::enabled);
		ui::Toggle("Air Check", &autocatch::aircheck);
		ImGui::SliderFloat("Range##ac", &autocatch::distance, 1, 45, "%.2f studs");
		ui::EndCard();

		 
		ui::BeginCard("##angle", { 0, 200.f });
		ui::SectionHeader("Angle Enhancer");
		ui::Toggle("Enable##angle", &angle::enabled);
		ui::Toggle("Angle Notification", &angle::notify);
		ui::Toggle("Air Check", &angle::aircheck);
		ui::Tooltip("Only allows velocity boost while in air, may cause AE to be inconsistent");
		unsigned long long mn = 0, mx = 1000;
		ImGui::SliderScalar("Time##angle", ImGuiDataType_U64, &angle::angle_time, &mn, &mx, "%llu ms");
		ImGui::SliderFloat("Height##angle", &angle::height, 0, 50, "%.2f");
		ui::EndCard();
	}

	 
	else if (page == 1)
	{
		static const char* Modes[] = { "Manual", "Camera" };

		 
		ui::BeginCard("##qba", { 0, 335.f });
		ui::SectionHeader("Quarterback Aimbot");

		ui::Toggle("Enable QBA", &qba::enabled);
		ui::TooltipOnHover("Enabled QBA (obviously)\nTo use it hover over a player and press 'Q' by default (changeable in 'Keybinds' tab) to throw the ball.");

		ui::Toggle("Visualizer", &qba::visualizer);
		ui::Tooltip("Visualize Target, Mode, Angle and Power");
		ui::Toggle("Require Target Lock", &qba::RequireLock);
		ui::Tooltip("If this is ON then the QBA will only allow a throw when there is a target locked :D");
		ui::Toggle("Ensure Accuracy", &qba::EnsureAccuracy);
		ui::Tooltip("The QBA will wait until your In Game power matches the needed power");
		ui::Toggle("QB+ Mode", &qba::QBAPlusMode);
		ui::TooltipOnHover("!!!ONLY ENABLE IF YOU HAVE QB+ GAMEPASS!!!\n\nSet your power step to 1. This feature will make your throws accurate without needing to wait, glooks.");
		ui::Toggle("Auto Angle", &qba::autoAngle);
		ui::TooltipOnHover("Automatically adjust the angle for the throw type");
		ui::Toggle("Auto Throw Type", &qba::AutoThrowType);
		ui::TooltipOnHover("Automatically choose the best throw type for the selected reciever");
		ui::Toggle("Smart Passing", &qba::SmartPassing);
		ui::Tooltip("Adjust the throw spot to not be interceptable by surrounding defenders");

		ImGui::SetNextItemWidth(180.f);
		if (ImGui::BeginCombo("Aim Mode", qba::AimMode.c_str()))
		{
			for (auto& opt : Modes) {
				bool sel = qba::AimMode == opt;
				if (ImGui::Selectable(opt, sel)) qba::AimMode = opt;
				if (sel) ImGui::SetItemDefaultFocus();
			}
			ImGui::EndCombo();
		}

		if (qba::AimMode == "Manual")
		{
			ColorSwatch("##dotcolor", "##dotcolordodo", qba::manual_mode_dot_color);
			ColorSwatch("#outdorcolor", "##outdorcolordootdoot", qba::maunal_mode_out_color);
		}
		
		ui::Tooltip("Select the Aim Mode\nCamera: Look at the throw spot\nManual: render a Circle in the sky to show where to aim");
		 

		if (qba::AimMode == "Manual")
		{
			SliderFloat("Mouse Threshold", &qba::mouse_threshold, 3.f, 30.f, "%.1f px");
			ui::Tooltip("Minimum distance from the throw spot in order for the aimbot to throw");
		}

		ui::Divider();
		ImGui::TextColored(ui::kMuted, "Leads");

		static const std::vector<std::string> kLeadKeys = { "Dime","Dive","Bullet","Jump","Fit" };
		static int curr = 0;

		if (ImGui::ArrowButton("##prev", ImGuiDir_Left))
			curr = (curr - 1 + (int)kLeadKeys.size()) % (int)kLeadKeys.size();
		ImGui::SameLine();
		ImGui::TextColored(ui::kText, "%s", kLeadKeys[curr].c_str());
		ImGui::SameLine();
		if (ImGui::ArrowButton("##next", ImGuiDir_Right))
			curr = (curr + 1) % (int)kLeadKeys.size();

		auto& lead = qba::leads[kLeadKeys[curr]];
		ImGui::SliderFloat("X Lead", &lead.x, 0.f, 10.f, "%.2f studs");
		ImGui::SliderFloat("Y Lead", &lead.y, -3.f, 5.f, "%.2f studs");

		ui::Divider();
		ImGui::TextColored(ui::kMuted, "Anti Out Of Bounds");
		ui::Toggle("Enable Anti-OOB", &qba::AntiOOB);
		ImGui::SliderFloat("X Tolerance", &qba::AntiOOBxTolerance, 0, 25, "%.2f studs");
		ImGui::SliderFloat("Z Tolerance", &qba::AntiOOBzTolerance, 0, 25, "%.2f studs");
		ui::EndCard();

		 
		ui::BeginCard("##kicker", { 0, 190.f });
		ui::SectionHeader("Kicker Aimbot");
		ui::Toggle("Enable Kicker", &kicking::enabled);
		ImGui::SliderInt("Angle##kick", &kicking::angle, 25, 49, "%d deg");
		ImGui::SliderFloat("Power##kick", &kicking::power, 36.f, 96.f, "%.0f pwr");
		ImGui::SliderFloat("Accuracy", &kicking::accuracy, 1.f, 100.f, "%.0f%%");
		ui::EndCard();
	}


	 
	else if (page == 2)
	{


		 
		ui::BeginCard("##ballpath", { 0, 150.f });
		ui::SectionHeader("Ball Path");
		ui::Toggle("Enable##bp", &ballpath::enabled);
		ColorSwatch("BallPathPicker", "##bpcolor", ballpath::color);
		ui::Toggle("Outline##bp", &ballpath::outline);
		ui::EndCard();

		 
		ui::BeginCard("##jumppoint", { 0, 150.f });
		ui::SectionHeader("Jump Point");
		ui::Toggle("Enable##jp", &jumpPoint::enabled);
		ColorSwatch("JumpPointPicker", "##jpcolor", jumpPoint::color);
		ui::Toggle("Outline##jp", &jumpPoint::outline);
		ui::EndCard();

		ui::BeginCard("##carriervis", { 0, 100.f });
		ui::SectionHeader("Visualize Future Carrier position");
		ui::Toggle("Enable##car", &cv::enabled);
		ColorSwatch("VisualizerDotFutrurePicker", "##idekwhattonamethisatp0", cv::dot_color);
		ui::TooltipOnHover("Dot Color");
		ColorSwatch("VisualizerLineFutrurePicker", "##idekwhattonamethisatp1", cv::line_color);
		ui::TooltipOnHover("Line Color");
		ui::EndCard();
	}

	 
	else if (page == 3)
	{
		ui::BeginCard("##defense", { 0, 160.f });
		ui::SectionHeader("Defense");

		static const char* Modes[] = { "Blatant", "Legit" };

		ui::Toggle("Block Reach", &blocking::enabled);

		if (ImGui::BeginCombo("Block Reach Mode", blocking::blockMode.c_str()))
		{
			for (auto& opt : Modes) {
				bool sel = blocking::blockMode == opt;
				if (ImGui::Selectable(opt, sel)) blocking::blockMode = opt;
				if (sel) ImGui::SetItemDefaultFocus();
			}
			ImGui::EndCombo();
		}

		ui::Tooltip("Block Reach Mode\n\nLegit: Only expands horizontal reach\n\nBlatant: Expands reach in all directions as a cube radius");


		ImGui::SliderFloat("Block Range", &blocking::blockRange, 1, 20, "%.2f studs");
		ui::EndCard();

		ui::BeginCard("##autoswat", { 0, 122.f });
		ui::SectionHeader("Auto Swat");
		ui::Toggle("Auto Swat", &autoswat::enabled);
		ImGui::SliderFloat("Range##swat", &autoswat::distance, 1, 20, "%.2f studs");
		ui::EndCard();
	}

	 
	else if (page == 4)
	{

		ui::BeginCard("##jumppower", { 0, 150.f });
		ui::SectionHeader("High Jump");
		ui::Toggle("Enabled", &jumppower::enabled);
		ui::Tooltip("Basically just JumpPower but worse due to not having access to roblox physics engine, please don't complain about this not working very well.");
		SliderFloat("Jump Strength", &jumppower::strength, 0.f, 40.f, "%.2f studs");
		ui::Toggle("Ignore Jump Cooldown", &jumppower::ignorejpc);
		ui::Tooltip("Allows the High Jump to ignore Jump Cooldown, if you would just like No Jump Cooldown thne turn on High Jump and set Jump Strength to 0");
		ui::EndCard();


		ui::BeginCard("##quickteleport", { 0, 130.f });
		ui::SectionHeader("Quick Teleport");
		ui::Toggle("Enabled", &quicktp::enabled);
		ImGui::SliderFloat("Teleport Range", &quicktp::range, 1, 5, "%.2f studs");
		ui::EndCard();

		ui::BeginCard("##bighead", { 0, 190.f });
		ui::SectionHeader("Big Head");
		ui::Toggle("Enabled", &bighead::enabled);
		ImGui::SliderFloat("Size", &bighead::Size, 1.f, 30.f, "%2.f studs");
		ui::Toggle("Visualize", &bighead::visualize);
		ColorSwatch("##bigheadcolor", "###bigheadcol", bighead::color);
		ui::Toggle("Air Check", &bighead::aircheck);
		ui::Tooltip("Only enables big head when in air");
		ui::EndCard();

		ui::BeginCard("##autoobboost", { 0, 190.f });
		ui::SectionHeader("Auto Boost");
		ui::Toggle("Enabled", &autoboost::enabled);
		ImGui::SliderFloat("Activation Distance", &autoboost::activation_distance, 5.f, 40.f, "%.2f studs");
		ImGui::SliderFloat("Boost Speed", &autoboost::boost_speed, 50.f, 100.f, "%.2f");
		ImGui::SliderFloat("Boost Delay", &autoboost::boost_delay, 0.f, 500.f, "%.0f ms");
		ui::EndCard();

		ui::BeginCard("##trolling", { 0, 130.f });
		ui::SectionHeader("Trolling");
		ui::Toggle("No Out Of Bounds", &oob::enabled);
		ui::Toggle("No Move Restrictions", &noRestrictions::enabled);
		ui::EndCard();
	}

	 
	else if (page == 5)
	{
		ui::BeginCard("##keybinds", { 0, 0 });
		keybinds::RenderTab();
		ui::EndCard();
	}

	 
	else if (page == 6)
	{
		float inputH = ImGui::GetFrameHeightWithSpacing() + 4.f;
		ImGui::PushStyleColor(ImGuiCol_ChildBg, ui::kPanel);
		ImGui::PushStyleColor(ImGuiCol_Border, ui::kBorder);
		ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 6.f);
		ImGui::BeginChild("##chatmsgs", { 0, -(inputH + 8.f) }, true);

		for (auto& msg : wiiconnect::messages)
		{
			ImGui::TextColored(ui::kMuted, "[%s]", msg.timestamp.c_str());
			ImGui::SameLine();
			ImGui::TextColored(HexToImVec4(msg.color), "%s:", msg.username.c_str());
			ImGui::SameLine();
			ImGui::TextWrapped("%s", msg.text.c_str());
		}
		if (wiiconnect::scrollToBottom) {
			ImGui::SetScrollHereY(1.f);
			wiiconnect::scrollToBottom = false;
		}
		ImGui::EndChild();
		ImGui::PopStyleVar();
		ImGui::PopStyleColor(2);

		ImGui::SetNextItemWidth(-(60.f));
		if (ImGui::InputText("##ChatInput", wiiconnect::inputBuf,
			IM_ARRAYSIZE(wiiconnect::inputBuf),
			ImGuiInputTextFlags_EnterReturnsTrue))
		{
			wiiconnect::post();
			ImGui::SetKeyboardFocusHere(-1);
		}
		ImGui::SameLine();
		if (ImGui::Button("Send", { 52.f, 0 })) wiiconnect::post();
	}

	static bool sp = true;
	static bool hidden = false;
	static bool dc = false;
	static bool consoleactive = true;
	static const char* Modes[] = { "Manual", "Camera" };
	static const char* current = Modes[1];

	if (dc && !consoleactive) { consoleactive = true;  Util::CreateConsole(); }
	else if (!dc && consoleactive) { consoleactive = false; Util::DestroyConsole(); }
	if (sp && !hidden) { SetWindowDisplayAffinity(overlay, WDA_EXCLUDEFROMCAPTURE); hidden = true; }
	else if (!sp && hidden) { hidden = false; SetWindowDisplayAffinity(overlay, WDA_NONE); }

	 
	else if (page == 7)
	{
		static std::string statusMsg = {};
		static float       statusTimer = 0.f;

		 
		float configH = 100.f +
			(config::blob.entries.size() * ImGui::GetTextLineHeightWithSpacing()) + 128.f;
		ui::BeginCard("##configs", { 0, configH });
		ui::SectionHeader("Configs");

		ImGui::SetNextItemWidth(180.f);
		ImGui::InputText("##CfgName", config::newConfigName, IM_ARRAYSIZE(config::newConfigName));
		ImGui::SameLine();
		if (ImGui::Button("Create")) {
			std::string n(config::newConfigName);
			if (!n.empty()) { config::Create(n); memset(config::newConfigName, 0, sizeof(config::newConfigName)); }
		}
		ui::Divider();

		for (int i = 0; i < (int)config::blob.entries.size(); i++) {
			bool sel = config::selectedIndex == i;
			if (ImGui::Selectable(config::blob.entries[i].name.c_str(), sel))
				config::selectedIndex = i;
		}

		ui::Divider();
		bool has = config::selectedIndex >= 0 && config::selectedIndex < (int)config::blob.entries.size();
		if (!has) ImGui::BeginDisabled();
		if (ImGui::Button("Load") && has) {
			config::Load(config::selectedIndex);
			for (auto& opt : Modes) if (qba::AimMode == opt) { current = opt; break; }
		}


		ImGui::SameLine();
		if (ImGui::Button("Save") && has) config::Save(config::selectedIndex);
		ImGui::SameLine();
		if (ImGui::Button("Delete") && has) config::Delete(config::selectedIndex);
		if (!has) ImGui::EndDisabled();

		ui::Divider();

		 
		bool canExport = has;
		if (!canExport) ImGui::BeginDisabled();
		if (ImGui::Button("Export to Clipboard") && canExport) {
			std::string encoded = config::ExportToString(config::selectedIndex);
			if (!encoded.empty()) {
				ImGui::SetClipboardText(encoded.c_str());
				statusMsg = "Exported \"" + config::blob.entries[config::selectedIndex].name + "\" to clipboard!";
				statusTimer = 3.f;
			}
		}
		if (!canExport) ImGui::EndDisabled();

		ImGui::SameLine();

		 
		if (ImGui::Button("Import from Clipboard")) {
			const char* clip = ImGui::GetClipboardText();
			if (clip && clip[0] != '\0') {
				bool ok = config::ImportFromString(std::string(clip));
				if (ok) {
					statusMsg = "Imported \"" + config::blob.entries.back().name + "\" successfully!";
					statusTimer = 3.f;
				}
				else {
					statusMsg = "Import failed — invalid or corrupted config.";
					statusTimer = 3.f;
				}
			}
			else {
				statusMsg = "Clipboard is empty.";
				statusTimer = 3.f;
			}
		}

		 
		if (statusTimer > 0.f) {
			statusTimer -= ImGui::GetIO().DeltaTime;
			float alpha = min(1.f, statusTimer);
			bool isErr = statusMsg.find("failed") != std::string::npos
				|| statusMsg.find("empty") != std::string::npos
				|| statusMsg.find("invalid") != std::string::npos;
			ImVec4 col = isErr ? ui::kRed : ui::kGreen;
			col.w = alpha;
			ImGui::TextColored(col, "%s", statusMsg.c_str());
		}


		ui::EndCard();

		 
		ui::BeginCard("##misc", { 0, 155.f });
		ui::SectionHeader("Misc");
		ui::Toggle("Stream Proof", &sp);
		ui::Toggle("Show Debug Console", &dc);
		ui::Toggle("Hide Visuals When Unfocused", &globals::hideDrawings);
		ui::EndCard();
	}

	ImGui::EndChild();
	ImGui::PopStyleVar();
	ImGui::PopStyleColor();
	ImGui::End();
}
