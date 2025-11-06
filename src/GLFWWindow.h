#pragma once
#include "config.h"
class GLFWWindow 
{
private:
	GLFWwindow* window = nullptr;
	VkSurfaceKHR surface = VK_NULL_HANDLE;
	VkInstance instance = VK_NULL_HANDLE;
	VkApplicationInfo applicationInfo{};
public:
	virtual ~GLFWWindow();
	void CreateWindow(unsigned int width, unsigned int height, const char *windowName);
	void PollEvents();
	bool ShouldClose();
	VkSurfaceKHR CreateVulkanSurface();
	void CreateVulkanInstance(VkStructureType structureType, std::string appName);
	VkSurfaceKHR GetSurface() const { return surface; };
	VkInstance GetInstance() const { return instance; };
	inline GLFWwindow* GetHandle() const { return window; };
	void ResizeWindow();
	void DestroyWindow();
};

