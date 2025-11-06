#include "VulkanDevice.h"
#include <set>
void VulkanDevice::PickPhysicalDevice(VkInstance instance, VkSurfaceKHR surface)
{
    uint32_t deviceCount = 0;
    vkEnumeratePhysicalDevices(instance, &deviceCount, nullptr);
    if (deviceCount == 0)
        throw std::runtime_error("No Vulkan-compatible GPU found!");

    std::vector<VkPhysicalDevice> devices(deviceCount);
    vkEnumeratePhysicalDevices(instance, &deviceCount, devices.data());

    std::cout << "\n\033[36mFound " << deviceCount << " Vulkan-capable GPU(s):\n\033[0m";

    VkPhysicalDevice bestDevice = VK_NULL_HANDLE;
    VkPhysicalDevice fallbackDevice = VK_NULL_HANDLE;

    for (uint32_t i = 0; i < deviceCount; ++i)
    {
        VkPhysicalDeviceProperties props;
        vkGetPhysicalDeviceProperties(devices[i], &props);

        std::cout << "\033[36m [" << i << "] " << props.deviceName <<"\033[0m"<< std::endl;

        if (props.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU)
        {
            bestDevice = devices[i];
            std::cout << "\033[32mAuto-selected discrete GPU: "
                << props.deviceName << "\033[0m\n";
            break; // found best option
        }

        if (props.deviceType == VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU)
        {
            fallbackDevice = devices[i];
        }
    }
    if (bestDevice != VK_NULL_HANDLE)
    {
        this->physicalDevice = bestDevice; // write access violation this was nullptr
    }
    else if (fallbackDevice != VK_NULL_HANDLE)
    {
        physicalDevice = fallbackDevice;
        VkPhysicalDeviceProperties props;
        vkGetPhysicalDeviceProperties(physicalDevice, &props);
        std::cout << "\033[33mFallback to integrated GPU: "
            << props.deviceName << "\033[0m\n";
    }
    else
    {
        throw std::runtime_error("No suitable GPU found!");
    }
}

void VulkanDevice::CreateLogicalDevice(VkSurfaceKHR surface)
{
    const std::vector<const char*> deviceExtensions = {
       VK_KHR_SWAPCHAIN_EXTENSION_NAME
    };
    QueueFamilyIndices indices = FindQueueFamilies(surface);
    float queuePriority = 1.0f;
    std::vector<VkDeviceQueueCreateInfo> queueCreateInfos;
    std::set<uint32_t> uniqueQueueFamilies = {
        indices.graphicsFamilies.value(),
        indices.presentationFamilies.value()
    };
    VkDeviceQueueCreateInfo queueCreateInfo{};
    for (uint32_t queryFamily : uniqueQueueFamilies) {
	 queueCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
     queueCreateInfo.queueFamilyIndex = queryFamily;
	 queueCreateInfo.queueCount = 1;
	 queueCreateInfo.pQueuePriorities = &queuePriority;  
     queueCreateInfos.push_back(queueCreateInfo);
    }
	VkDeviceCreateInfo createInfo{};
    createInfo.enabledExtensionCount = static_cast<uint32_t>(deviceExtensions.size()); // main for creating swapchain
    createInfo.ppEnabledExtensionNames = deviceExtensions.data();// main for creating swapchain
	createInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
	createInfo.queueCreateInfoCount = static_cast<uint32_t>(queueCreateInfos.size());
	createInfo.pQueueCreateInfos = queueCreateInfos.data();

	VkResult result = vkCreateDevice(this->physicalDevice, &createInfo, nullptr, &this->logicalDevice);
	if (result != VK_SUCCESS) {
		throw std::runtime_error("\033[33mFailed to create logical device!\33[0m");
	}
    else {
        vkGetDeviceQueue(this->logicalDevice, indices.graphicsFamilies.value(), 0, &this->graphicsQueue);
        vkGetDeviceQueue(this->logicalDevice, indices.presentationFamilies.value(), 0, &this->presentQueue);
        std::cout << "\033[32mSuccessfully created logical device and retrieved queue handles\033[0m" << std::endl;
        std::cout << "Graphics Queue Family Index: " << indices.graphicsFamilies.value() << std::endl;
        std::cout << "Presentation Queue Family Index: " << indices.presentationFamilies.value() << std::endl;

        std::cout << "Graphics Queue Handle: " << this->graphicsQueue << std::endl;
        std::cout << "Presentation Queue Handle: " << this->presentQueue << std::endl;
    }
}

VulkanDevice::QueueFamilyIndices VulkanDevice::FindQueueFamilies(VkSurfaceKHR surface) const
{
    QueueFamilyIndices indices;
    uint32_t queueFamilyCount = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(this->physicalDevice, &queueFamilyCount, nullptr);
    std::vector<VkQueueFamilyProperties> queueFamilies(queueFamilyCount);
    vkGetPhysicalDeviceQueueFamilyProperties(this->physicalDevice, &queueFamilyCount, queueFamilies.data());

    for (uint32_t i = 0; i < queueFamilyCount; i++) {
        if (queueFamilies[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) {
            indices.graphicsFamilies = i;
            std::cout << "Graphics family indexing" << std::endl;
        }

        VkBool32 presentSupport = false;
        vkGetPhysicalDeviceSurfaceSupportKHR(this->physicalDevice, i, surface, &presentSupport);
        if (presentSupport) {
            indices.presentationFamilies = i;
            std::cout << "Present family indexing" << std::endl;
        }
        if (indices.isComplete()) {
            std::cout << "Queue families complete (graphics + present found)" << std::endl;
            break;
        }
    }

    return indices;
};
//Query GPU swapchain support
VulkanDevice::SwapChainSupportDetails
VulkanDevice::QuerySwapChainSupport(VkSurfaceKHR surface) const
{
    SwapChainSupportDetails details;
    // query for swapchain it support or not
    uint32_t presentModeCount;
    vkGetPhysicalDeviceSurfacePresentModesKHR(this->physicalDevice, surface, &presentModeCount, nullptr);
    vkGetPhysicalDeviceSurfaceCapabilitiesKHR(this->physicalDevice, surface, &details.capabilities); //
    uint32_t formatCount;
    vkGetPhysicalDeviceSurfaceFormatsKHR(this->physicalDevice, surface, &formatCount,nullptr);
    if (formatCount != 0) {
        details.formats.resize(formatCount);
        vkGetPhysicalDeviceSurfaceFormatsKHR(this->physicalDevice, surface, &presentModeCount, details.formats.data());
    }
    if (presentModeCount != 0) {
        details.presentModes.resize(presentModeCount);
        vkGetPhysicalDeviceSurfacePresentModesKHR(this->physicalDevice, surface, &presentModeCount, details.presentModes.data());

    }
    return details;
}
// Choose best surface format and present mode
VkSurfaceFormatKHR VulkanDevice::ChooseSwapSurfaceFormat(const std::vector<VkSurfaceFormatKHR>&availableFormats ) const
{
    for (const auto& availableFormat : availableFormats) {
        if (availableFormat.format == VK_FORMAT_B8G8R8A8_SRGB && availableFormat.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR) {
            return availableFormat;
        }
    }
    return availableFormats[0];
}
VkPresentModeKHR VulkanDevice::ChooseSwapPresentMode(const std::vector<VkPresentModeKHR>& availablePresentModes) const{
    for (const VkPresentModeKHR& availablePresentMode : availablePresentModes) {
        if(availablePresentMode == VK_PRESENT_MODE_MAILBOX_KHR) {
            return availablePresentMode; // mailbox swapchain
        }
    }
    return VK_PRESENT_MODE_FIFO_KHR;
}

// Create swapchain 
VkSwapchainKHR VulkanDevice::CreateSwapchain(VkSurfaceKHR surface, GLFWwindow* window)
{
    // Query swapchain support internally
    SwapChainSupportDetails swapDetails = QuerySwapChainSupport(surface);

    // Pick best format and present mode internally
    VkSurfaceFormatKHR surfaceFormat = ChooseSwapSurfaceFormat(swapDetails.formats);
    VkPresentModeKHR presentMode = ChooseSwapPresentMode(swapDetails.presentModes);

    // Determine the swap extent (resolution)
    VkExtent2D extent = swapDetails.capabilities.currentExtent;

    // Decide number of images in the swapchain
    uint32_t imageCount = swapDetails.capabilities.minImageCount + 1;
    if (swapDetails.capabilities.maxImageCount > 0 && imageCount > swapDetails.capabilities.maxImageCount) {
        imageCount = swapDetails.capabilities.maxImageCount;
    }

    // Prepare the create info struct
    VkSwapchainCreateInfoKHR createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
    createInfo.surface = surface;
    createInfo.minImageCount = imageCount;
    createInfo.imageFormat = surfaceFormat.format;
    this->swapchainImageFormat = surfaceFormat.format; // store format data in swapchain image format
    createInfo.imageColorSpace = surfaceFormat.colorSpace;
    createInfo.imageExtent = extent;
    createInfo.imageArrayLayers = 1;
    createInfo.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT;

    QueueFamilyIndices indices = FindQueueFamilies(surface);
    uint32_t queueFamilyIndices[] = { indices.graphicsFamilies.value(), indices.presentationFamilies.value() };

    if (indices.graphicsFamilies != indices.presentationFamilies) {
        createInfo.imageSharingMode = VK_SHARING_MODE_CONCURRENT;
        createInfo.queueFamilyIndexCount = 2;
        createInfo.pQueueFamilyIndices = queueFamilyIndices;
    }
    else {
        createInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
    }

    createInfo.preTransform = swapDetails.capabilities.currentTransform;
    createInfo.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
    createInfo.clipped = VK_TRUE;
    createInfo.oldSwapchain = VK_NULL_HANDLE;

    // Create the swapchain
    if (vkCreateSwapchainKHR(this->logicalDevice, &createInfo, nullptr, &this->swapchain) != VK_SUCCESS) {
        throw std::runtime_error("Failed to create SwapChain");
    }

    std::cout << "\033[32mSwapchain created successfully!\033[0m\n";
    return this->swapchain;
}
void VulkanDevice::CreateImageView() {
    uint32_t imageCount = 0;
    vkGetSwapchainImagesKHR(this->logicalDevice, this->swapchain, &imageCount, nullptr);
    this->swapchainImages.resize(imageCount);
    vkGetSwapchainImagesKHR(this->logicalDevice, this->swapchain, &imageCount, swapchainImages.data());
    this->swapchainImageViews.resize(imageCount);
    for (size_t i = 0; i < this->swapchainImages.size(); i++) {
        VkImageViewCreateInfo viewInfo{};
        viewInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        viewInfo.image = this->swapchainImages[i];
        viewInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
        viewInfo.format = this->swapchainImageFormat;
        viewInfo.components.r = VK_COMPONENT_SWIZZLE_IDENTITY;
        viewInfo.components.g = VK_COMPONENT_SWIZZLE_IDENTITY;
        viewInfo.components.b = VK_COMPONENT_SWIZZLE_IDENTITY;
        viewInfo.components.a = VK_COMPONENT_SWIZZLE_IDENTITY;
        viewInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        viewInfo.subresourceRange.baseMipLevel = 0;
        viewInfo.subresourceRange.baseArrayLayer = 0;
        viewInfo.subresourceRange.layerCount = 1;
        viewInfo.subresourceRange.levelCount = 1;
        if (vkCreateImageView(this->logicalDevice, &viewInfo,nullptr, &this->swapchainImageViews[i]) != VK_SUCCESS) {
            throw std::runtime_error("Failed to create image views!");
        }
        else {
            std::cout << "\033[32mSwapchain image views created successfully!\033[0m" << std::endl;
        }
    }
}