#pragma once
#include <d3d11.h>
#include <dxgi.h>
#include "../ext/imgui.h"
#include "../ext/imgui_impl_win32.h"
#include "../ext/imgui_impl_dx11.h"


#pragma comment(lib, "d3d11")
#pragma comment(lib, "dxgi")

class Renderer {
private:
	 
	bool createDevice();
	void createOverlay(const WCHAR* windowName);
	bool createImGui();

	 
	void destroyDevice();
	void destroyOverlay();
	void destroyImGui();

	 
	float getRefreshRate();

	static LRESULT CALLBACK window_procedure(HWND window, UINT msg, WPARAM wParam, LPARAM lParam);
public:
	void setupOverlay(const WCHAR* windowName) {
		createOverlay(windowName);

		createDevice();
		createImGui();
	}

	HWND getHwnd() const;
	void setupKeybinds();

	 
	~Renderer() {
		destroyDevice();
		destroyOverlay();
		destroyImGui();
	}

	 
	bool RenderMenu = true;

	 
	bool shouldRun = true;

	 
	void startRender();
	void endRender();
	ImFont* CascadiaCode;

	 
	 

	 
	 
	void render();

	 
	bool isWindowInForeground(HWND window) { return GetForegroundWindow() == window; }
	bool bringToForeground(HWND window) { return SetForegroundWindow(window); }

private:
	 
	HWND overlay;
	WNDCLASSEX wc;

	ID3D11Device* device;
	ID3D11DeviceContext* device_context;
	IDXGISwapChain* swap_chain;
	ID3D11RenderTargetView* render_targetview;
};