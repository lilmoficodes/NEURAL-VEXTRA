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
	std::vector<VkImage> swapchainImages;
	VkFormat swapchainImageFormat{};
	std::vector<VkImageView> swapchainImageViews{};
	VkExtent2D extent;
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
		 std::vector<VkSurfaceFormatKHR> formats{};
		 std::vector<VkPresentModeKHR> presentModes{};
	};
	 SwapChainSupportDetails QuerySwapChainSupport(VkSurfaceKHR surface) const;
	 //Choose best surface format and present mode
	VkSurfaceFormatKHR ChooseSwapSurfaceFormat(const std::vector<VkSurfaceFormatKHR>&availableformats) const;
	VkPresentModeKHR  ChooseSwapPresentMode(const std::vector<VkPresentModeKHR>& availablePresentModes) const;
    VkSwapchainKHR CreateSwapchain(VkSurfaceKHR surface, GLFWwindow *window) ;	
	void CreateImageView();
	VkDevice GetLogicalDevice() const { return this->logicalDevice; };
	VkPhysicalDevice GetPhysicalDevice() const { return this->physicalDevice; };
	VkQueue GetGraphicsQueue() const { return this->graphicsQueue; };
	VkQueue GetPresentQueue() const { return this->presentQueue; };
	VkFormat GetSwapchainImageFormat() const { return this->swapchainImageFormat; };
	const std::vector<VkImageView>& GetSwapchainImageViews() const { return this->swapchainImageViews; }
	VkSwapchainKHR GetSwapchain() const { return this->swapchain; };
	const std::vector<VkImage>& GetSwapchainImages() const {
		return this->swapchainImages;
	}

	VkExtent2D GetSwapchainExtent() const { return this->extent; }
};


