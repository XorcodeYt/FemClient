#include "overlay.h"


bool Overlay::Init()
{
	SetWindowFocus();
	if (!OverlaySettings::gameHWND)
		return false;
	if (!OverlayWindow::Name)
		return false;



	SetupWindow();
	DirectXInit();
	if (!DirectX9Interface::pDevice)
		return false;

	SetTheme();
	menu::InitMenu(DirectX9Interface::pDevice);


	if (IsWindow(OverlaySettings::gameHWND)) {
		RECT rect;
		GetWindowRect(OverlaySettings::gameHWND, &rect);
	}
	else {
		return false;
	}
	

	while (true)
	{
		GlobalRender();
	}

	return true;
}

void Overlay::SetWindowFocus()
{
	HWND hwnd = NULL;
	bool WindowFocus = false;

	while (hwnd == NULL)
	{

		hwnd = FindWindowA("UnrealWindow", NULL);
		Sleep(100);
	}

	//std::cout << "HWND: " << hwnd << std::endl;


	while (WindowFocus == false)
	{
		DWORD ForegroundWindowProcessID;
		GetWindowThreadProcessId(GetForegroundWindow(), &ForegroundWindowProcessID);
		if (hwnd)
		{

			OverlaySettings::gameHWND = hwnd;
			//std::cout << "gameHWND: " << gameHWND << std::endl;

			RECT TempRect;
			GetWindowRect(OverlaySettings::gameHWND, &TempRect);
			OverlaySettings::ScreenWidth = TempRect.right - TempRect.left;
			OverlaySettings::ScreenHeight = TempRect.bottom - TempRect.top;
			OverlaySettings::ScreenLeft = TempRect.left;
			OverlaySettings::ScreenRight = TempRect.right;
			OverlaySettings::ScreenTop = TempRect.top;
			OverlaySettings::ScreenBottom = TempRect.bottom;
			WindowFocus = true;
		}
	}
	OverlayWindow::Name = "FemClient";
}

void Overlay::GlobalRender()
{

	static RECT OldRect;
	ZeroMemory(&DirectX9Interface::Message, sizeof(MSG));

	while (DirectX9Interface::Message.message != WM_QUIT) {
		if (PeekMessage(&DirectX9Interface::Message, OverlayWindow::Hwnd, 0, 0, PM_REMOVE)) {
			TranslateMessage(&DirectX9Interface::Message);
			DispatchMessage(&DirectX9Interface::Message);
		}

		HWND ForegroundWindow = GetForegroundWindow();
		if (ForegroundWindow == OverlaySettings::gameHWND) {
			HWND TempProcessHwnd = GetWindow(ForegroundWindow, GW_HWNDPREV);
			SetWindowPos(OverlayWindow::Hwnd, TempProcessHwnd, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
		}

		RECT TempRect;
		POINT TempPoint;
		ZeroMemory(&TempRect, sizeof(RECT));
		ZeroMemory(&TempPoint, sizeof(POINT));

		GetClientRect(OverlaySettings::gameHWND, &TempRect);
		ClientToScreen(OverlaySettings::gameHWND, &TempPoint);

		TempRect.left = TempPoint.x;
		TempRect.top = TempPoint.y;

		ImGuiIO& io = ImGui::GetIO();
		io.ImeWindowHandle = OverlaySettings::gameHWND;

		POINT TempPoint2;
		GetCursorPos(&TempPoint2);
		io.MousePos.x = TempPoint2.x - TempPoint.x;
		io.MousePos.y = TempPoint2.y - TempPoint.y;

		if (GetAsyncKeyState(0x1)) {
			io.MouseDown[0] = true;
			io.MouseClicked[0] = true;
			io.MouseClickedPos[0].x = io.MousePos.x;
			io.MouseClickedPos[0].y = io.MousePos.y;
		}
		else {
			io.MouseDown[0] = false;
		}

		int currentScreenWidth = GetSystemMetrics(SM_CXSCREEN);
		int currentScreenHeight = GetSystemMetrics(SM_CYSCREEN);

		if (TempRect.left != OldRect.left || TempRect.right != OldRect.right ||
			TempRect.top != OldRect.top || TempRect.bottom != OldRect.bottom ||
			currentScreenWidth != OverlaySettings::ScreenWidth || currentScreenHeight != OverlaySettings::ScreenHeight) {

			OldRect = TempRect;
			OverlaySettings::ScreenWidth = currentScreenWidth;
			OverlaySettings::ScreenHeight = currentScreenHeight;
			DirectX9Interface::pParams.BackBufferWidth = OverlaySettings::ScreenWidth;
			DirectX9Interface::pParams.BackBufferHeight = OverlaySettings::ScreenHeight;

			SetWindowPos(OverlayWindow::Hwnd, (HWND)0, TempPoint.x, TempPoint.y, OverlaySettings::ScreenWidth, OverlaySettings::ScreenHeight, SWP_NOREDRAW);
			DirectX9Interface::pDevice->Reset(&DirectX9Interface::pParams);
		}

		ImGui_ImplDX9_NewFrame();
		ImGui_ImplWin32_NewFrame();
		ImGui::NewFrame();


		menu::RenderMenu();

		ImGui::EndFrame();
		DirectX9Interface::pDevice->SetRenderState(D3DRS_ZENABLE, false);
		DirectX9Interface::pDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, false);
		DirectX9Interface::pDevice->SetRenderState(D3DRS_SCISSORTESTENABLE, false);

		DirectX9Interface::pDevice->Clear(0, NULL, D3DCLEAR_TARGET, D3DCOLOR_ARGB(0, 0, 0, 0), 1.0f, 0);
		if (DirectX9Interface::pDevice->BeginScene() >= 0) {
			ImGui::Render();
			ImGui_ImplDX9_RenderDrawData(ImGui::GetDrawData());
			DirectX9Interface::pDevice->EndScene();
		}

		HRESULT result = DirectX9Interface::pDevice->Present(NULL, NULL, NULL, NULL);
		if (result == D3DERR_DEVICELOST && DirectX9Interface::pDevice->TestCooperativeLevel() == D3DERR_DEVICENOTRESET) {
			ImGui_ImplDX9_InvalidateDeviceObjects();
			DirectX9Interface::pDevice->Reset(&DirectX9Interface::pParams);
			ImGui_ImplDX9_CreateDeviceObjects();
		}
	}

	ImGui_ImplDX9_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImGui::DestroyContext();

	if (DirectX9Interface::pDevice != NULL) {
		DirectX9Interface::pDevice->EndScene();
		DirectX9Interface::pDevice->Release();
	}
	if (DirectX9Interface::Direct3D9 != NULL) {
		DirectX9Interface::Direct3D9->Release();
	}
	DestroyWindow(OverlayWindow::Hwnd);
	UnregisterClass(OverlayWindow::WindowClass.lpszClassName, OverlayWindow::WindowClass.hInstance);

}

bool Overlay::DirectXInit()
{
	if (FAILED(Direct3DCreate9Ex(D3D_SDK_VERSION, &DirectX9Interface::Direct3D9))) {
		return false;
	}

	D3DPRESENT_PARAMETERS Params = { 0 };
	Params.Windowed = TRUE;
	Params.SwapEffect = D3DSWAPEFFECT_DISCARD;
	Params.hDeviceWindow = OverlayWindow::Hwnd;
	Params.MultiSampleQuality = D3DMULTISAMPLE_NONE;
	Params.BackBufferFormat = D3DFMT_A8R8G8B8;
	Params.BackBufferWidth = OverlaySettings::ScreenWidth;
	Params.BackBufferHeight = OverlaySettings::ScreenHeight;
	//	Params.PresentationInterval = D3DPRESENT_INTERVAL_ONE;
	Params.PresentationInterval = D3DPRESENT_INTERVAL_ONE;
	Params.EnableAutoDepthStencil = TRUE;
	Params.AutoDepthStencilFormat = D3DFMT_D16;
	//	Params.PresentationInterval = D3DPRESENT_INTERVAL_ONE;
	Params.FullScreen_RefreshRateInHz = D3DPRESENT_RATE_DEFAULT;
	//Params.Windowed = FALSE; // Use fullscreen mode

	if (FAILED(DirectX9Interface::Direct3D9->CreateDeviceEx(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, OverlayWindow::Hwnd, D3DCREATE_HARDWARE_VERTEXPROCESSING, &Params, 0, &DirectX9Interface::pDevice))) {
		DirectX9Interface::Direct3D9->Release();
		return false;
	}

	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();
	ImGui::GetIO().WantCaptureMouse || ImGui::GetIO().WantTextInput || ImGui::GetIO().WantCaptureKeyboard;
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

	ImGui_ImplWin32_Init(OverlayWindow::Hwnd);
	ImGui_ImplDX9_Init(DirectX9Interface::pDevice);
	DirectX9Interface::Direct3D9->Release();
	return true;
}

void Overlay::SetupWindow()
{
	OverlayWindow::WindowClass = {
	sizeof(WNDCLASSEX), 0, this->WindowProc, 0, 0, nullptr, LoadIcon(nullptr, IDI_APPLICATION), LoadCursor(nullptr, IDC_ARROW), nullptr, nullptr, OverlayWindow::Name, LoadIcon(nullptr, IDI_APPLICATION)
	};

	RegisterClassEx(&OverlayWindow::WindowClass);

	if (OverlaySettings::gameHWND) {
		static RECT TempRect = { NULL };
		static POINT TempPoint;
		GetClientRect(OverlaySettings::gameHWND, &TempRect);
		ClientToScreen(OverlaySettings::gameHWND, &TempPoint);
		TempRect.left = TempPoint.x;
		TempRect.top = TempPoint.y;
		OverlaySettings::ScreenWidth = GetSystemMetrics(SM_CXSCREEN);
		OverlaySettings::ScreenHeight = GetSystemMetrics(SM_CYSCREEN);
	}

	OverlayWindow::Hwnd = CreateWindowEx(
		WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
		OverlayWindow::Name, OverlayWindow::Name,
		WS_POPUP | WS_VISIBLE,
		0, 0, OverlaySettings::ScreenWidth, OverlaySettings::ScreenHeight,
		NULL, NULL, 0, NULL
	);

	DwmExtendFrameIntoClientArea(OverlayWindow::Hwnd, &DirectX9Interface::Margin);

	SetWindowLong(OverlayWindow::Hwnd, GWL_EXSTYLE, WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW);
	ShowWindow(OverlayWindow::Hwnd, SW_SHOW);
	UpdateWindow(OverlayWindow::Hwnd);
}


LRESULT CALLBACK  Overlay::WindowProc(HWND hWnd, UINT Message, WPARAM wParam, LPARAM lParam)
{

	if (ImGui_ImplWin32_WndProcHandler(hWnd, Message, wParam, lParam))
	{
		return true;
	}


	switch (Message) {
	case WM_DESTROY:
		if (DirectX9Interface::pDevice != NULL) {
			DirectX9Interface::pDevice->EndScene();
			DirectX9Interface::pDevice->Release();
		}
		if (DirectX9Interface::Direct3D9 != NULL) {
			DirectX9Interface::Direct3D9->Release();
		}
		PostQuitMessage(0);
		//exit(4);
		break;
	case WM_SIZE:
		if (DirectX9Interface::pDevice != NULL && wParam != SIZE_MINIMIZED) {
			ImGui_ImplDX9_InvalidateDeviceObjects();
			DirectX9Interface::pParams.BackBufferWidth = LOWORD(lParam);
			DirectX9Interface::pParams.BackBufferHeight = HIWORD(lParam);
			HRESULT hr = DirectX9Interface::pDevice->Reset(&DirectX9Interface::pParams);
			if (hr == D3DERR_INVALIDCALL)
				IM_ASSERT(0);
			ImGui_ImplDX9_CreateDeviceObjects();
		}
		break;
	case WM_SYSCOMMAND:
		if ((wParam & 0xfff0) == SC_KEYMENU)
			return 0;
		break;
	default:
		return DefWindowProc(hWnd, Message, wParam, lParam);
		break;
	}
	return 0;
}

void Overlay::SetTheme()
{
	ImGuiIO& io = ImGui::GetIO();
	ImGuiStyle& style = ImGui::GetStyle();

	ImGui::StyleColorsDark();

	style.WindowPadding = ImVec2(8, 8);
	style.FramePadding = ImVec2(6, 4);
	style.ItemSpacing = ImVec2(6, 6);
	style.WindowRounding = 8.0f;
	style.FrameRounding = 8.0f;
	style.ScrollbarRounding = 12.0f;
	style.ChildRounding = 8.0f;
	style.GrabRounding = 4.0f;
	style.TabRounding = 4.0f;
	style.WindowTitleAlign = ImVec2(0.5f, 0.5f); 

	ImVec4 accentColor = ImVec4(0.40f, 0.60f, 0.80f, 1.00f);

	style.Colors[ImGuiCol_Text] = ImVec4(1.00f, 1.00f, 1.00f, 0.85f);
	style.Colors[ImGuiCol_WindowBg] = ImVec4(0.07f, 0.08f, 0.10f, 1.00f); 
	style.Colors[ImGuiCol_ChildBg] = ImVec4(0.08f, 0.09f, 0.11f, 1.00f); 
	style.Colors[ImGuiCol_FrameBg] = ImVec4(0.18f, 0.21f, 0.25f, 1.00f);

	style.Colors[ImGuiCol_FrameBgHovered] = ImVec4(0.25f, 0.28f, 0.33f, 1.00f);
	style.Colors[ImGuiCol_FrameBgActive] = ImVec4(0.30f, 0.33f, 0.38f, 1.00f);

	style.Colors[ImGuiCol_TitleBg] = ImVec4(0.08f, 0.10f, 0.13f, 1.00f);
	style.Colors[ImGuiCol_TitleBgActive] = style.Colors[ImGuiCol_WindowBg]; 

	style.Colors[ImGuiCol_Header] = ImVec4(0.20f, 0.23f, 0.27f, 1.00f);
	style.Colors[ImGuiCol_HeaderHovered] = ImVec4(0.30f, 0.33f, 0.38f, 1.00f);
	style.Colors[ImGuiCol_HeaderActive] = ImVec4(0.35f, 0.38f, 0.43f, 1.00f);

	style.Colors[ImGuiCol_Button] = style.Colors[ImGuiCol_FrameBg];
	style.Colors[ImGuiCol_ButtonHovered] = style.Colors[ImGuiCol_FrameBgHovered];
	style.Colors[ImGuiCol_ButtonActive] = style.Colors[ImGuiCol_FrameBgActive];

	style.Colors[ImGuiCol_CheckMark] = accentColor;
	style.Colors[ImGuiCol_SliderGrab] = accentColor;
	style.Colors[ImGuiCol_SliderGrabActive] = ImVec4(0.60f, 0.80f, 1.00f, 1.00f); 
	style.Colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.30f, 0.33f, 0.38f, 1.00f);
	style.Colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.40f, 0.43f, 0.48f, 1.00f);
	style.Colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.50f, 0.53f, 0.58f, 1.00f);

	style.Colors[ImGuiCol_Separator] = ImVec4(0.30f, 0.33f, 0.38f, 0.50f);


//	io.Fonts->AddFontFromFileTTF("C:\\Windows\\Fonts\\arial.ttf", 16.5f);



	io.Fonts->Build();

}
