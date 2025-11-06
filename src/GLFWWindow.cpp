#include "GLFWWindow.h"
#include "../Utils/ErrorToast.h"
ErrorToast toast;
void GLFWWindow::CreateWindow(unsigned int width, unsigned int height, const char *windowName) {
	if (!glfwInit()) {
		toast.ShowGLFWToast(400, 90, "Failed to initialized glfw");
		return;
	}
	glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
	glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
	window = glfwCreateWindow(width, height, windowName, nullptr, nullptr);
	if (!window) {
		toast.ShowGLFWToast(400, 90, "Failed to create glfw window");
		glfwTerminate();
		return;
	}
	std::cout<<"Successfully to created glfw window" << std::endl;
};
 void GLFWWindow::PollEvents(){
	 glfwPollEvents();
};
 bool GLFWWindow::ShouldClose() {
	 return glfwWindowShouldClose(window);
 };
 VkSurfaceKHR GLFWWindow::CreateVulkanSurface()
 {
	 const VkResult result = glfwCreateWindowSurface(instance, window, nullptr, &surface);
	 if (surface != VK_NULL_HANDLE) {
		 std::cout << "Vulkan Surface already exists" << std::endl;
	 }
	 if (result != VK_SUCCESS) {
		 std::cerr << "\033[031mFailed to create Vulkan surface! VkResult: \033[0m" << result << std::endl;
		 surface = VK_NULL_HANDLE;
		 return VK_NULL_HANDLE;
	 }
	 std::cout << "\033[36mVulkan Surface Created Successfully\033[0m" << std::endl;
	 return surface;
 }
 void GLFWWindow::ResizeWindow() {
	 glfwSetFramebufferSizeCallback(window, [](GLFWwindow* win, int width, int height) {
		 std::cout << "Window resized: " << width<< " x " <<height <<std::endl;
		});
	 
 }
void GLFWWindow::DestroyWindow() {
	{
		{
			if (surface != VK_NULL_HANDLE) 
			{
				vkDestroySurfaceKHR(instance, surface, nullptr);
				surface = VK_NULL_HANDLE;
				std::cout << "Vulkan  surface destroyed" << std::endl;
			}
			if (instance != VK_NULL_HANDLE) {
				vkDestroyInstance(instance, nullptr);
				std::cout << "Vulkan instance destroyed" << std::endl;
			}
		}
	}
	if (window) {
	glfwDestroyWindow(window);
	}

	glfwTerminate();
	std::cout << "\033[32mWindow Destroyed\033[0m" << std::endl;
 }
void GLFWWindow::CreateVulkanInstance(VkStructureType structureType, std::string appName) {
	applicationInfo.sType = structureType;
	applicationInfo.pApplicationName = appName.c_str();
	applicationInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
	applicationInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
	applicationInfo.apiVersion = VK_API_VERSION_1_3;
	uint32_t glfwExtensionCount = 0;
	const char** glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);
	VkInstanceCreateInfo createInfo{};
	createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
	createInfo.pApplicationInfo = &applicationInfo;
	createInfo.enabledExtensionCount = glfwExtensionCount;
	createInfo.ppEnabledExtensionNames = glfwExtensions;
	if (vkCreateInstance(&createInfo, nullptr, &instance) != VK_SUCCESS) {
		toast.ShowGLFWToast(400, 90, "Failed to create Vulkan Instance!");
		throw std::runtime_error("Failed to create Vulkan Instance!");
	}
	else {
		std::cout << "Vulkan instance created" << std::endl;
	}

}
GLFWWindow::~GLFWWindow()
{
	std::cout << "[GLFW Window Destroyeed]" << std::endl;
}
