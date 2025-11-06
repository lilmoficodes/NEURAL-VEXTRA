#pragma once
#include "GLFWWindow.h"
#include "VulkanDevice.h"
class Engine
{
private:
	GLFWWindow* Wwindow = { nullptr };
	VulkanDevice* VDevice = new VulkanDevice();
public:
	Engine();
   ~Engine();
	void Init();
	void Run();
	void Shutdown();
};

