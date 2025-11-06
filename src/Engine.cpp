#include "Engine.h"
Engine::Engine() {
	std::cout << "Engine Initialized" << std::endl;	
	Wwindow = new GLFWWindow();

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
};
void Engine::Run() {
	while (!Wwindow->ShouldClose()) {
		Wwindow->PollEvents();
	}
};
void Engine::Shutdown() {
	if (Wwindow) {
	Wwindow->DestroyWindow();
	}
	

	Wwindow = nullptr;
	VDevice = nullptr;
	std::cout << "Engine shutdown completed and garbage collected" << std::endl;
};
Engine::~Engine() {	
	delete Wwindow;
	delete VDevice;
	std::cout << "Engine Destroyed" << std::endl;		
};