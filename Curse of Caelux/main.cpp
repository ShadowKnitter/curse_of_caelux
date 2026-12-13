// main.cpp - Win32 + DirectX11 + Dear ImGui base (working)
#include <string>

#include "map generation.h"
int tileWidth;

//gifs
#include <vector>
#include "stb_image.h"

//imGUI
#include "ImGUI/imgui.h"
#include "ImGUI/imgui_impl_win32.h"
#include "ImGUI/imgui_impl_dx11.h"

//backends
#include <tchar.h>
#include <d3d11.h>
#include <dxgi.h>
#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")

static ID3D11Device* g_pd3dDevice = nullptr;
static ID3D11DeviceContext* g_pd3dDeviceContext = nullptr;
static IDXGISwapChain* g_pSwapChain = nullptr;
static ID3D11RenderTargetView* g_mainRenderTargetView = nullptr;

static bool CreateDeviceD3D(HWND hWnd);
static void CleanupDeviceD3D();
static void CreateRenderTarget();
static void CleanupRenderTarget();
static LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

int APIENTRY _tWinMain(HINSTANCE hInstance, HINSTANCE, LPTSTR, int)
{
    WNDCLASSEX wc = { sizeof(WNDCLASSEX), CS_CLASSDC, WndProc, 0L, 0L,
                      hInstance, nullptr, nullptr, nullptr, nullptr,
                      _T("ImGuiBase"), nullptr };
    ::RegisterClassEx(&wc);

    HWND hwnd = ::CreateWindow(wc.lpszClassName, _T("Curse of Caelux"),
        WS_OVERLAPPEDWINDOW, 100, 100, 1280, 720,
        nullptr, nullptr, wc.hInstance, nullptr);
        SetWindowLongPtr(hwnd, GWL_STYLE, WS_POPUP | WS_VISIBLE);
        int width = GetSystemMetrics(SM_CXSCREEN);
        int height = width/18*10;
        SetWindowPos(hwnd, HWND_TOP, 0, 0, width, height, SWP_FRAMECHANGED | SWP_SHOWWINDOW);

    if (!CreateDeviceD3D(hwnd))
    {
        CleanupDeviceD3D();
        ::UnregisterClass(wc.lpszClassName, wc.hInstance);
        return 1;
    }

    ::ShowWindow(hwnd, SW_SHOWDEFAULT);
    ::UpdateWindow(hwnd);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;

    //Style and Colors
    ImGui::StyleColorsDark();
    ImGuiStyle& style = ImGui::GetStyle();
  


    ImGui_ImplWin32_Init(hwnd);
    ImGui_ImplDX11_Init(g_pd3dDevice, g_pd3dDeviceContext);



    LoadGIF(g_pd3dDevice, gif_data1, gif_size1);

    bool done = false;
    bool open = true;
    bool checkbox = false;
    generateMap();
    //int terrain[10][18] = { {0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17},{ 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17 },{ 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17 },{ 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17 },{ 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17 },{ 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17 },{ 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17 },{ 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17 },{ 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17 },{ 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17 } };

    while (!done)
    {
        MSG msg;
        while (::PeekMessage(&msg, nullptr, 0U, 0U, PM_REMOVE))
        {
            ::TranslateMessage(&msg);
            ::DispatchMessage(&msg);
            if (msg.message == WM_QUIT)
                done = true;
        }
        if (done)
            break;

        //create ImGUI frame
        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();

        //EVERYTHING GOES HERE
        tileWidth = io.DisplaySize.x / 18;
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 18; j++){
                std::string title = std::to_string(i) + ", " + std::to_string(j);
                std::string type = std::to_string(terrain[i][j]);


                ImGui::SetNextWindowSize(ImVec2(tileWidth, tileWidth));
                ImGui::SetNextWindowPos(ImVec2(tileWidth*j, tileWidth*i));
                ImGui::Begin(title.c_str(), &open, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize);
                //RenderGIFAnimation(ImGui::GetIO().DeltaTime);
                ImGui::Text(type.c_str());
                ImGui::End();
            }
        }

        //Renders
        ImGui::Render();

        const float clear_color[4] = { 0.08f, 0.08f, 0.10f, 1.0f };
        g_pd3dDeviceContext->OMSetRenderTargets(1, &g_mainRenderTargetView, nullptr);
        g_pd3dDeviceContext->ClearRenderTargetView(g_mainRenderTargetView, clear_color);
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

        g_pSwapChain->Present(1, 0);
    }

    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();

    CleanupDeviceD3D();
    ::DestroyWindow(hwnd);
    ::UnregisterClass(wc.lpszClassName, wc.hInstance);

    return 0;
}


//ImGUI methods
static bool CreateDeviceD3D(HWND hWnd)
{
    DXGI_SWAP_CHAIN_DESC sd{};
    sd.BufferCount = 2;
    sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.OutputWindow = hWnd;
    sd.SampleDesc.Count = 1;
    sd.Windowed = TRUE;
    sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

    UINT createDeviceFlags = 0;
#ifdef _DEBUG
    createDeviceFlags |= D3D11_CREATE_DEVICE_DEBUG;
#endif

    D3D_FEATURE_LEVEL featureLevel;
    const D3D_FEATURE_LEVEL featureLevelArray[2] = {
        D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_0
    };

    HRESULT res = D3D11CreateDeviceAndSwapChain(
        nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, createDeviceFlags,
        featureLevelArray, 2, D3D11_SDK_VERSION,
        &sd, &g_pSwapChain, &g_pd3dDevice, &featureLevel, &g_pd3dDeviceContext
    );

    if (res != S_OK)
        return false;

    CreateRenderTarget();
    return true;
}

static void CleanupDeviceD3D()
{
    CleanupRenderTarget();
    if (g_pSwapChain) { g_pSwapChain->Release(); g_pSwapChain = nullptr; }
    if (g_pd3dDeviceContext) { g_pd3dDeviceContext->Release(); g_pd3dDeviceContext = nullptr; }
    if (g_pd3dDevice) { g_pd3dDevice->Release(); g_pd3dDevice = nullptr; }
}

static void CreateRenderTarget()
{
    ID3D11Texture2D* pBackBuffer = nullptr;
    g_pSwapChain->GetBuffer(0, IID_PPV_ARGS(&pBackBuffer));
    if (pBackBuffer)
    {
        g_pd3dDevice->CreateRenderTargetView(pBackBuffer, nullptr, &g_mainRenderTargetView);
        pBackBuffer->Release();
    }
}

static void CleanupRenderTarget()
{
    if (g_mainRenderTargetView) { g_mainRenderTargetView->Release(); g_mainRenderTargetView = nullptr; }
}

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

static LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    if (ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam))
        return true;

    switch (msg)
    {
    case WM_SIZE:
        if (g_pd3dDevice != nullptr && wParam != SIZE_MINIMIZED)
        {
            CleanupRenderTarget();
            g_pSwapChain->ResizeBuffers(0, (UINT)LOWORD(lParam), (UINT)HIWORD(lParam), DXGI_FORMAT_UNKNOWN, 0);
            CreateRenderTarget();
        }
        return 0;

    case WM_SYSCOMMAND:
        if ((wParam & 0xfff0) == SC_KEYMENU)
            return 0;
        break;

    case WM_DESTROY:
        ::PostQuitMessage(0);
        return 0;
    }
    return ::DefWindowProc(hWnd, msg, wParam, lParam);
}


//STB Image methods
struct GIFFrame {
    ID3D11ShaderResourceView* texture;
    float delay;
};

std::vector<GIFFrame> gifFrames;
int currentFrame = 0;
float frameTime = 0.0f;

ID3D11ShaderResourceView* CreateTextureFromMemory(ID3D11Device* device, unsigned char* data, int width, int height) {
    ID3D11Texture2D* texture = nullptr;
    D3D11_TEXTURE2D_DESC desc = {};
    desc.Width = width;
    desc.Height = height;
    desc.MipLevels = 1;
    desc.ArraySize = 1;
    desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    desc.SampleDesc.Count = 1;
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;

    D3D11_SUBRESOURCE_DATA initData = {};
    initData.pSysMem = data;
    initData.SysMemPitch = width * 4;

    HRESULT hr = device->CreateTexture2D(&desc, &initData, &texture);

    ID3D11ShaderResourceView* textureView = nullptr;
    hr = device->CreateShaderResourceView(texture, nullptr, &textureView);
    texture->Release();

    return textureView;
}
int* delays = nullptr;
void LoadGIF(ID3D11Device* device, const unsigned char* gif_data, size_t gif_size) {
    int width, height, frames, components;
    unsigned char* frame_data = stbi_load_gif_from_memory(gif_data, gif_size, &delays, &width, &height, &frames, &components, 4);

    for (int i = 0; i < frames; i++) {
        unsigned char* frame = frame_data + (i * width * height * 4);
        ID3D11ShaderResourceView* texture = CreateTextureFromMemory(device, frame, width, height);
        GIFFrame gifFrame = { texture, 0.1f };
        gifFrames.push_back(gifFrame);
    }

    stbi_image_free(frame_data);
}

void RenderGIFAnimation(float deltaTime) {
    if (gifFrames.empty()) {
        ImGui::Text("No gif loaded.");
        return;
    }

    frameTime += deltaTime;

    if (frameTime >= gifFrames[currentFrame].delay) {
        frameTime = 0.0f;
        currentFrame = (currentFrame + 1) % gifFrames.size();
    }

    ImGui::Image((void*)gifFrames[currentFrame].texture, ImVec2(128, 128));
}