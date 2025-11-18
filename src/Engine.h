#pragma once
#include "GLFWWindow.h"
#include "VulkanDevice.h"
#include "RendererPipeline.h"
class Engine
{
private:
	GLFWWindow* Wwindow = new GLFWWindow();
	VulkanDevice* VDevice = new VulkanDevice();
	RendererPipeline* renderPipeline = new RendererPipeline(VDevice);
public:
	Engine();
   ~Engine();
	void Init();
	void Run();
	void Shutdown();
};

