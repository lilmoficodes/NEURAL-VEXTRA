#pragma once
#include "config.h"
#include <optional>
class VulkanDevice
{
private:
	VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
	VkDevice logicalDevice = VK_NULL_HANDLE;
	VkQueue graphicsQueue = VK_NULL_HANDLE;
	VkQueue presentQueue = VK_NULL_HANDLE;
	VkSwapchainKHR swapchain = VK_NULL_HANDLE;

public:
	void PickPhysicalDevice(VkInstance instance, VkSurfaceKHR surface);
	void CreateLogicalDevice(VkSurfaceKHR surface);
	struct QueueFamilyIndices {
		std::optional<uint32_t> graphicsFamilies;
		std::optional <uint32_t> presentationFamilies;
	bool isComplete() const {
		return graphicsFamilies.has_value() && presentationFamilies.has_value();

	};
	};
	 QueueFamilyIndices FindQueueFamilies(VkSurfaceKHR surface) const;
	 //Query GPU swapchain support
	 struct SwapChainSupportDetails {
		 VkSurfaceCapabilitiesKHR capabilities;
		 std::vector<VkSurfaceFormatKHR> formats;
		 std::vector<VkPresentModeKHR> presentModes;
	};
	 SwapChainSupportDetails QuerySwapChainSupport(VkSurfaceKHR surface) const;
	 //Choose best surface format and present mode
	VkSurfaceFormatKHR ChooseSwapSurfaceFormat(const std::vector<VkSurfaceFormatKHR>&availableformats) const;
	VkPresentModeKHR  ChooseSwapPresentMode(const std::vector<VkPresentModeKHR>& availablePresentModes) const;
    VkSwapchainKHR CreateSwapchain(VkSurfaceKHR surface, GLFWwindow *window) ;	
};


