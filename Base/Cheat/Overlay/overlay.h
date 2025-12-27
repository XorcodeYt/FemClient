#pragma once
#include "Windows.h"
#include  <iostream>
#include <d3d9.h>
#include <d3dx9math.h>
#include <Uxtheme.h>
#include <d3dcompiler.h>
#include <TlHelp32.h>
#include <fstream>
#include <dwmapi.h>

#include "imgui.h"
#include "../Menu/menu.h"
#include <imgui_impl_dx9.h>
#include "imgui_impl_win32.h"
#include <imgui_notify.h>

#pragma comment(lib, "d3d9.lib")
#pragma comment(lib, "dxguid.lib")

inline extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);




namespace OverlayWindow
{
	inline WNDCLASSEX WindowClass;
	inline HWND Hwnd;
	inline LPCSTR Name;
}

namespace DirectX9Interface
{
	inline IDirect3D9Ex* Direct3D9 = NULL;
	inline IDirect3DDevice9Ex* pDevice = NULL;
	inline D3DPRESENT_PARAMETERS pParams = { NULL };
	inline MARGINS Margin = { -1 };
	inline MSG Message = { NULL };
};

namespace OverlaySettings
{
	inline HWND gameHWND;
	inline int ScreenHeight = NULL;
	inline int ScreenWidth = NULL;
	inline int ScreenLeft = NULL;
	inline int ScreenRight = NULL;
	inline int ScreenTop = NULL;
	inline int ScreenBottom = NULL;

	inline float ScreenCenterX = ScreenWidth / 2;
	inline float ScreenCenterY = ScreenHeight / 2;
}

class Overlay
{
public:
	bool Init();
private:

	void SetWindowFocus();
	void GlobalRender();
	bool DirectXInit();
	void SetupWindow();
	static LRESULT CALLBACK WindowProc(HWND hWnd, UINT Message, WPARAM wParam, LPARAM lParam);
};

inline Overlay* overlay;