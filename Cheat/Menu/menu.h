#pragma once
#include "imgui.h"
#include "imgui_impl_dx9.h"
#include "imgui_impl_win32.h"
#include <d3d9.h>
#include <tchar.h>
#include <d3dx9.h>
#include <iostream>
#include "bytes.h"
#pragma comment(lib, "d3dx9.lib")
#include "../Features/CheatConfig.h"
#include "../Features/Features.h"

namespace menu {
    void RenderMenu();
    void InitMenu(LPDIRECT3DDEVICE9 g_pd3dDevice);

    inline bool menu_open = false;
    inline float openAnim = 1.0f;
    inline float animDuration = 0.3f;

    namespace vars {
        inline int selected_tab = 0;
        inline ImFont* font = nullptr;
        inline LPDIRECT3DDEVICE9 g_pd3dDevice = nullptr;
        inline LPDIRECT3DTEXTURE9 dxLogoTexture = nullptr;
    }
}
