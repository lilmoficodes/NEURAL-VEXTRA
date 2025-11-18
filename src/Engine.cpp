#include "Engine.h"
Engine::Engine() {
	std::cout << "Engine Initialized" << std::endl;
};
void Engine::Init() {
	Wwindow->CreateWindow(800,600, "Neural Vextra");	
	Wwindow->ResizeWindow();
	Wwindow->CreateVulkanInstance(VK_STRUCTURE_TYPE_APPLICATION_INFO, "Neural Vextra");
	Wwindow->CreateVulkanSurface();
	VDevice->PickPhysicalDevice(Wwindow->GetInstance(), Wwindow->GetSurface());
	VDevice->CreateLogicalDevice(Wwindow->GetSurface());
	VDevice->FindQueueFamilies(Wwindow->GetSurface());
	VDevice->CreateSwapchain(Wwindow->GetSurface(), Wwindow->GetHandle());
	VDevice->CreateImageView();  
	renderPipeline->CreateRenderPass();
    renderPipeline->CreateGraphicsPipeline();
};
void Engine::Run() {
	while (!Wwindow->ShouldClose()) {
		Wwindow->PollEvents();
	}
};
void Engine::Shutdown() {
    // 1. Destroy rendering pipeline first (uses logical device)
    if (renderPipeline) {
        delete renderPipeline;
        renderPipeline = nullptr;
    }

    // 2. Destroy Vulkan device (swapchain, queues, logical device)
    if (VDevice) {
        delete VDevice;
        VDevice = nullptr;
    }

    // 3. Destroy window (surface, Vulkan instance)
    if (Wwindow) {
        Wwindow->DestroyWindow();
        delete Wwindow;
        Wwindow = nullptr;
    }

    std::cout << "Engine shutdown completed safely" << std::endl;
}

Engine::~Engine() {		
	std::cout << "Engine Destroyed" << std::endl;		
};