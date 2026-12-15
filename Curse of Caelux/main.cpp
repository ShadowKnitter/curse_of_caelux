#include <algorithm>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>
#include "map generation.h"
#include "characters.h"
#include "expedition.h"

int tileWidth;
bool open = true;

// gifs
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

// imGUI
#include "ImGUI/imgui.h"
#include "ImGUI/imgui_impl_win32.h"
#include "ImGUI/imgui_impl_dx11.h"

// backends
#include <tchar.h>
#include <d3d11.h>
#include <dxgi.h>
#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")

struct GIFFrame {
    ID3D11ShaderResourceView* texture = nullptr;
    float delay = 3.0f; // seconds
};

struct GIFAnimation {
    std::vector<GIFFrame> frames;
    int currentFrame = 0;
    float frameTime = 0.0f;

    void Update(float deltaTime) {
        if (frames.empty()) return;
        frameTime += deltaTime;
        while (frameTime >= frames[currentFrame].delay) {
            frameTime -= frames[currentFrame].delay;
            currentFrame = (currentFrame + 1) % static_cast<int>(frames.size());
        }
    }

    ID3D11ShaderResourceView* CurrentTexture() const {
        if (frames.empty()) return nullptr;
        return frames[currentFrame].texture;
    }

    void Release() {
        for (auto& f : frames) {
            if (f.texture) {
                f.texture->Release();
                f.texture = nullptr;
            }
        }
        frames.clear();
        currentFrame = 0;
        frameTime = 0.0f;
    }
};

//Terrain Assets
GIFAnimation grass;

GIFAnimation path;
GIFAnimation pathUp;
GIFAnimation pathLeft;
GIFAnimation pathRight;
GIFAnimation pathDown;
GIFAnimation pathUpLeft;
GIFAnimation pathUpRight;
GIFAnimation pathLeftDown;
GIFAnimation pathRightDown;
GIFAnimation pathTopLeft;
GIFAnimation pathTopRight;
GIFAnimation pathBottomLeft;
GIFAnimation pathBottomRight;

GIFAnimation forest;

GIFAnimation rock;
GIFAnimation rockUp;
GIFAnimation rockLeft;
GIFAnimation rockRight;
GIFAnimation rockDown;
GIFAnimation rockUpLeft;
GIFAnimation rockUpRight;
GIFAnimation rockLeftDown;
GIFAnimation rockRightDown;
GIFAnimation rockTopLeft;
GIFAnimation rockTopRight;
GIFAnimation rockBottomLeft;
GIFAnimation rockBottomRight;
GIFAnimation rockUpLeftRight;
GIFAnimation rockUpLeftDown;
GIFAnimation rockUpRightDown;
GIFAnimation rockLeftRightDown;
GIFAnimation rockUpLeftRightDown;


std::unordered_map<std::string, const GIFAnimation*> terrainAnims = {
{ "grass", &grass },

{ "path", &path },
{ "pathUp", &pathUp },
{ "pathLeft", &pathLeft },
{ "pathRight", &pathRight },
{ "pathDown", &pathDown },
{ "pathUpLeft", &pathUpLeft },
{ "pathUpRight", &pathUpRight },
{ "pathLeftDown", &pathLeftDown },
{ "pathRightDown", &pathRightDown },
{ "pathTopLeft", &pathTopLeft },
{ "pathTopRight", &pathTopRight },
{ "pathBottomLeft", &pathBottomLeft },
{ "pathBottomRight", &pathBottomRight },

{ "forest", &forest },

{ "rock", &rock },
{ "rockUp", &rockUp },
{ "rockLeft", &rockLeft },
{ "rockRight", &rockRight },
{ "rockDown", &rockDown },
{ "rockUpLeft", &rockUpLeft },
{ "rockUpRight", &rockUpRight },
{ "rockLeftDown", &rockLeftDown },
{ "rockRightDown", &rockRightDown },
{ "rockTopLeft", &rockTopLeft },
{ "rockTopRight", &rockTopRight },
{ "rockBottomLeft", &rockBottomLeft },
{ "rockBottomRight", &rockBottomRight },
//{ "rockUpLeftRight", &rockUpLeftRight },
//{ "rockUpLeftDown", &rockUpLeftDown },
//{ "rockUpRightDown", &rockUpRightDown },
//{ "rockLeftRightDown", &rockLeftRightDown },
{ "rockUpLeftRightDown", &rockUpLeftRightDown }
};


//Character Assets
GIFAnimation shadowIdle;

std::unordered_map<std::string, const GIFAnimation*> characterAnims = {
{ "ShadowIdle", &shadowIdle },
};



static ID3D11Device* g_pd3dDevice = nullptr;
static ID3D11DeviceContext* g_pd3dDeviceContext = nullptr;
static IDXGISwapChain* g_pSwapChain = nullptr;
static ID3D11RenderTargetView* g_mainRenderTargetView = nullptr;

static bool CreateDeviceD3D(HWND hWnd);
static void CleanupDeviceD3D();
static void CreateRenderTarget();
static void CleanupRenderTarget();
static LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

ID3D11ShaderResourceView* CreateTextureFromMemory(ID3D11Device* device, unsigned char* data, int width, int height) {
    if (!device || !data || width <= 0 || height <= 0) return nullptr;

    ID3D11Texture2D* texture = nullptr;
    D3D11_TEXTURE2D_DESC desc = {};
    desc.Width = static_cast<UINT>(width);
    desc.Height = static_cast<UINT>(height);
    desc.MipLevels = 1;
    desc.ArraySize = 1;
    desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    desc.SampleDesc.Count = 1;
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;

    D3D11_SUBRESOURCE_DATA initData = {};
    initData.pSysMem = data;
    initData.SysMemPitch = static_cast<UINT>(width * 4);

    HRESULT hr = device->CreateTexture2D(&desc, &initData, &texture);
    if (FAILED(hr) || !texture) return nullptr;

    ID3D11ShaderResourceView* textureView = nullptr;
    hr = device->CreateShaderResourceView(texture, nullptr, &textureView);
    texture->Release();

    return SUCCEEDED(hr) ? textureView : nullptr;
}

GIFAnimation LoadGIFAnimation(ID3D11Device* device, const std::vector<unsigned char>& gif_bytes) {
    GIFAnimation anim;
    if (!device || gif_bytes.empty()) return anim;

    int width = 0, height = 0, frames = 0, components = 0;
    int* raw_delays = nullptr;

    unsigned char* frame_data = stbi_load_gif_from_memory(
        gif_bytes.data(),
        static_cast<int>(gif_bytes.size()),
        &raw_delays,
        &width,
        &height,
        &frames,
        &components,
        4
    );

    if (!frame_data || frames <= 0 || width <= 0 || height <= 0) {
        if (raw_delays) stbi_image_free(raw_delays);
        if (frame_data) stbi_image_free(frame_data);
        return anim;
    }

    anim.frames.reserve(static_cast<size_t>(frames));
    const size_t frame_stride = static_cast<size_t>(width) * static_cast<size_t>(height) * 4;

    for (int i = 0; i < frames; i++) {
        unsigned char* frame_pixels = frame_data + (static_cast<size_t>(i) * frame_stride);
        ID3D11ShaderResourceView* srv = CreateTextureFromMemory(device, frame_pixels, width, height);

        // stbi delays are in centiseconds (10 ms); fallback to 0.1s if 0
        float delay_sec = (raw_delays && raw_delays[i] > 0) ? (raw_delays[i] / 100.0f) : 0.1f;
        anim.frames.push_back({ srv, delay_sec });
    }

    if (raw_delays) stbi_image_free(raw_delays);
    stbi_image_free(frame_data);
    return anim;
}

void loadTerrainImg(int type) {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 18; j++) {
            if (terrain[i][j] == type) {
                std::string title = std::to_string(i) + ", " + std::to_string(j);
                std::string text = std::to_string(terrain[i][j]);

                ImGui::SetNextWindowSize(ImVec2(tileWidth, tileWidth));
                ImGui::SetNextWindowPos(ImVec2(tileWidth*j, tileWidth*i));
                ImGui::Begin(title.c_str(), &open, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoBringToFrontOnFocus);

                std::string name;
                switch (type) {
                    case 0:
                        name = "grass";
                        break;
                    case 1:
                        name = "path";
                        break;
                    case 2:
                        name = "forest";
                        break;
                    case 3:
                        name = "rock";
                        break;
                }
                std::string nameOriginal = name;
                
                if (type == 1 || type == 3) {
                    if (i<1 || (i>=1 && terrain[i - 1][j] != type)) {
                        name += "Up";
                    }
                    if (j >= 1 && terrain[i][j-1] != type) {
                        name += "Left";
                    }
                    if (j <= 16 && terrain[i][j + 1] != type) {
                        name += "Right";
                    }
                    if (i > 8 || (i <= 8 && terrain[i + 1][j] != type)) {
                        name += "Down";
                    }
                    if (name == nameOriginal) {
                        if (i < 1 || (i >= 1 && j >= 1 && terrain[i-1][j-1] != type)) {
                            name += "TopLeft";
                        }
                        if (i < 1 || (i >= 1 && j <= 16 && terrain[i-1][j+1] != type)) {
                            name += "TopRight";
                        }
                        if (i > 8 || (i <= 8 && j >= 1 && terrain[i+1][j-1] != type)) {
                            name += "BottomLeft";
                        }
                        if (i > 8 || (i <= 8 && j <= 16 && terrain[i+1][j+1] != type)) {
                            name += "BottomRight";
                        }
                    }
                }

                auto anim = terrainAnims.find(name);

                if (anim != terrainAnims.end()) {
                    const GIFAnimation* tileAnim = anim->second; // value from the map (const GIFAnimation*)

                    if (tileAnim != nullptr) {
                        ImTextureID tex_id = reinterpret_cast<ImTextureID>(tileAnim->CurrentTexture());
                        if (tex_id) {
                            ImGui::Image(tex_id, ImVec2(tileWidth, tileWidth));
                        }
                    }
                }
                else {
                    terrain[i][j] = 0;
                }

                ImGui::End();
            }
        }
    }
}

void loadCharacterImg(Character character) {

    ImGui::SetNextWindowSize(ImVec2(tileWidth, tileWidth));
    ImGui::SetNextWindowPos(ImVec2(tileWidth * character.location[1], tileWidth * character.location[0]));
  
    ImGui::Begin(character.getName().c_str(), &open, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoBackground);

    auto anim = characterAnims.find(character.getName()+character.getCurrentAction());

    if (anim != characterAnims.end()) {
        const GIFAnimation* charAnim = anim->second; // value from the map (const GIFAnimation*)

        if (charAnim != nullptr) {
            ImTextureID tex_id = reinterpret_cast<ImTextureID>(charAnim->CurrentTexture());
            if (tex_id) {
                ImGui::Image(tex_id, ImVec2(tileWidth, tileWidth));
            }
        }
    }

    ImGui::End();
}

std::vector<unsigned char> ReadGifBytes(const char* filePath) {
    std::ifstream file(filePath, std::ios::binary | std::ios::ate);
    if (!file) {
        return {};
    }

    std::streamsize size = file.tellg();
    if (size <= 0) {
        return {};
    }

    std::vector<unsigned char> bytes(static_cast<size_t>(size));
    file.seekg(0, std::ios::beg);
    if (!file.read(reinterpret_cast<char*>(bytes.data()), size)) {
        return {};
    }

    return bytes;
}

int APIENTRY _tWinMain(HINSTANCE hInstance, HINSTANCE, LPTSTR, int)
{
    WNDCLASSEX wc = { sizeof(WNDCLASSEX), CS_CLASSDC, WndProc, 0L, 0L, hInstance, nullptr, nullptr, nullptr, nullptr, _T("ImGuiBase"), nullptr };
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

    // Style and Colors
    ImGui::StyleColorsDark();
    ImGuiStyle& style = ImGui::GetStyle();
    (void)style;

    ImGui_ImplWin32_Init(hwnd);
    ImGui_ImplDX11_Init(g_pd3dDevice, g_pd3dDeviceContext);

    bool done = false;
    newExpedition();

    grass = LoadGIFAnimation(g_pd3dDevice, ReadGifBytes("img/Grass.gif"));

    path = LoadGIFAnimation(g_pd3dDevice, ReadGifBytes("img/path/Path.gif"));
    pathUp = LoadGIFAnimation(g_pd3dDevice, ReadGifBytes("img/path/PathUp.gif"));
    pathLeft = LoadGIFAnimation(g_pd3dDevice, ReadGifBytes("img/path/PathLeft.gif"));
    pathRight = LoadGIFAnimation(g_pd3dDevice, ReadGifBytes("img/path/PathRight.gif"));
    pathDown = LoadGIFAnimation(g_pd3dDevice, ReadGifBytes("img/path/PathDown.gif"));
    pathUpLeft = LoadGIFAnimation(g_pd3dDevice, ReadGifBytes("img/path/PathUpLeft.gif"));
    pathUpRight = LoadGIFAnimation(g_pd3dDevice, ReadGifBytes("img/path/PathUpRight.gif"));
    pathLeftDown = LoadGIFAnimation(g_pd3dDevice, ReadGifBytes("img/path/PathLeftDown.gif"));
    pathRightDown = LoadGIFAnimation(g_pd3dDevice, ReadGifBytes("img/path/PathRightDown.gif"));
    pathTopLeft = LoadGIFAnimation(g_pd3dDevice, ReadGifBytes("img/path/PathTopLeft.gif"));
    pathTopRight = LoadGIFAnimation(g_pd3dDevice, ReadGifBytes("img/path/PathTopRight.gif"));
    pathBottomLeft = LoadGIFAnimation(g_pd3dDevice, ReadGifBytes("img/path/PathBottomLeft.gif"));
    pathBottomRight = LoadGIFAnimation(g_pd3dDevice, ReadGifBytes("img/path/PathBottomRight.gif"));

    forest = LoadGIFAnimation(g_pd3dDevice, ReadGifBytes("img/Forest.gif"));
    
    rock = LoadGIFAnimation(g_pd3dDevice, ReadGifBytes("img/rock/Rock.gif"));
    rockUp = LoadGIFAnimation(g_pd3dDevice, ReadGifBytes("img/rock/RockUp.gif"));
    rockLeft = LoadGIFAnimation(g_pd3dDevice, ReadGifBytes("img/rock/RockLeft.gif"));
    rockRight = LoadGIFAnimation(g_pd3dDevice, ReadGifBytes("img/rock/RockRight.gif"));
    rockDown = LoadGIFAnimation(g_pd3dDevice, ReadGifBytes("img/rock/RockDown.gif"));
    rockUpLeft = LoadGIFAnimation(g_pd3dDevice, ReadGifBytes("img/rock/RockUpLeft.gif"));
    rockUpRight = LoadGIFAnimation(g_pd3dDevice, ReadGifBytes("img/rock/RockUpRight.gif"));
    rockLeftDown = LoadGIFAnimation(g_pd3dDevice, ReadGifBytes("img/rock/RockLeftDown.gif"));
    rockRightDown = LoadGIFAnimation(g_pd3dDevice, ReadGifBytes("img/rock/RockRightDown.gif"));
    rockTopLeft = LoadGIFAnimation(g_pd3dDevice, ReadGifBytes("img/rock/RockTopLeft.gif"));
    rockTopRight = LoadGIFAnimation(g_pd3dDevice, ReadGifBytes("img/rock/RockTopRight.gif"));
    rockBottomLeft = LoadGIFAnimation(g_pd3dDevice, ReadGifBytes("img/rock/RockBottomLeft.gif"));
    rockBottomRight = LoadGIFAnimation(g_pd3dDevice, ReadGifBytes("img/rock/RockBottomRight.gif"));
    rockUpLeftRight = LoadGIFAnimation(g_pd3dDevice, ReadGifBytes("img/rock/RockUpLeftRight.gif"));
    rockUpLeftDown = LoadGIFAnimation(g_pd3dDevice, ReadGifBytes("img/rock/RockUpLeftDown.gif"));
    rockUpRightDown = LoadGIFAnimation(g_pd3dDevice, ReadGifBytes("img/rock/RockUpRightDown.gif"));
    rockLeftRightDown = LoadGIFAnimation(g_pd3dDevice, ReadGifBytes("img/rock/RockLeftRightDown.gif"));
    rockUpLeftRightDown = LoadGIFAnimation(g_pd3dDevice, ReadGifBytes("img/rock/RockUpLeftRightDown.gif"));

    shadowIdle = LoadGIFAnimation(g_pd3dDevice, ReadGifBytes("img/characters/ShadowIdle.gif"));
    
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
 
        tileWidth = io.DisplaySize.x / 18;

        // Create ImGui frame
        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();

        //EVERYTHING GOES HERE
        //grassAnim.Update(io.DeltaTime);
        //path.Update(io.DeltaTime);
        //forestAnim.Update(io.DeltaTime);
        //rockAnim.Update(io.DeltaTime);
        shadowIdle.Update(io.DeltaTime);


        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));

        loadTerrainImg(1);
        loadTerrainImg(2);
        loadTerrainImg(3);
        loadTerrainImg(0);

        for (int i = 0; i < numOfEnemies; i++) {
            loadCharacterImg(enemies[i]);
        }


        ImGui::PopStyleVar(2);

        // Render
        ImGui::Render();

        const float clear_color[4] = { 0.08f, 0.08f, 0.10f, 1.0f };
        g_pd3dDeviceContext->OMSetRenderTargets(1, &g_mainRenderTargetView, nullptr);
        g_pd3dDeviceContext->ClearRenderTargetView(g_mainRenderTargetView, clear_color);
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

        g_pSwapChain->Present(1, 0);
    }

    grass.Release();

    path.Release();
    pathUp.Release();
    pathLeft.Release();
    pathRight.Release();
    pathDown.Release();
    pathUpLeft.Release();
    pathUpRight.Release();
    pathLeftDown.Release();
    pathRightDown.Release();
    pathTopLeft.Release();
    pathTopRight.Release();
    pathBottomLeft.Release();
    pathBottomRight.Release();

    forest.Release();

    rock.Release();
    rockUp.Release();
    rockLeft.Release();
    rockRight.Release();
    rockDown.Release();
    rockUpLeft.Release();
    rockUpRight.Release();
    rockLeftDown.Release();
    rockRightDown.Release();
    rockTopLeft.Release();
    rockTopRight.Release();
    rockBottomLeft.Release();
    rockBottomRight.Release();
    rockUpLeftRight.Release();
    rockUpLeftDown.Release();
    rockUpRightDown.Release();
    rockLeftRightDown.Release();
    rockUpLeftRightDown.Release();

    shadowIdle.Release();

    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();

    CleanupDeviceD3D();
    ::DestroyWindow(hwnd);
    ::UnregisterClass(wc.lpszClassName, wc.hInstance);

    return 0;
}

// ImGUI methods
static bool CreateDeviceD3D(HWND hWnd) {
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

static void CleanupDeviceD3D() {
    CleanupRenderTarget();
    if (g_pSwapChain) { g_pSwapChain->Release(); g_pSwapChain = nullptr; }
    if (g_pd3dDeviceContext) { g_pd3dDeviceContext->Release(); g_pd3dDeviceContext = nullptr; }
    if (g_pd3dDevice) { g_pd3dDevice->Release(); g_pd3dDevice = nullptr; }
}

static void CreateRenderTarget() {
    ID3D11Texture2D* pBackBuffer = nullptr;
    g_pSwapChain->GetBuffer(0, IID_PPV_ARGS(&pBackBuffer));
    if (pBackBuffer) {
        g_pd3dDevice->CreateRenderTargetView(pBackBuffer, nullptr, &g_mainRenderTargetView);
        pBackBuffer->Release();
    }
}

static void CleanupRenderTarget() {
    if (g_mainRenderTargetView) {
        g_mainRenderTargetView->Release();
        g_mainRenderTargetView = nullptr;
    }
}

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
static LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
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