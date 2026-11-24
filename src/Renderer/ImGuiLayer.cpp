#include "ImGuiLayer.hpp"

#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlgpu3.h>

#include "Frame.hpp"
#include "GpuDevice.hpp"
#include "Log.hpp"

ImGuiLayer::ImGuiLayer(SDL_Window* window, const GpuDevice& device) {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    ImGui::StyleColorsDark();

    ImGui_ImplSDL3_InitForSDLGPU(window);
    ImGui_ImplSDLGPU3_InitInfo info{};
    info.Device = device.GetHandle();
    info.ColorTargetFormat = device.GetSwapchainFormat();
    info.MSAASamples = SDL_GPU_SAMPLECOUNT_1;
    ImGui_ImplSDLGPU3_Init(&info);

    LOG_INFO("UI initialized");
}

ImGuiLayer::~ImGuiLayer() {
    ImGui_ImplSDLGPU3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();

    LOG_DEBUG("UI destroyed");
}

void ImGuiLayer::HandleEvent(const SDL_Event& event) { ImGui_ImplSDL3_ProcessEvent(&event); }

void ImGuiLayer::BeginFrame() {
    ImGui_ImplSDLGPU3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();
}

void ImGuiLayer::Render(Frame& frame) const {
    ImGui::Render();
    ImDrawData* dd = ImGui::GetDrawData();
    if (!frame.HasSwapchain() || dd->DisplaySize.x <= 0) {
        return;
    }

    auto* cmd = frame.GetCommandBuffer();
    ImGui_ImplSDLGPU3_PrepareDrawData(dd, cmd);

    SDL_GPUColorTargetInfo target{};
    target.texture = frame.GetSwapchainTexture();
    target.load_op = SDL_GPU_LOADOP_LOAD;
    target.store_op = SDL_GPU_STOREOP_STORE;

    SDL_GPURenderPass* pass = SDL_BeginGPURenderPass(cmd, &target, 1, nullptr);
    ImGui_ImplSDLGPU3_RenderDrawData(dd, cmd, pass);
    SDL_EndGPURenderPass(pass);
}