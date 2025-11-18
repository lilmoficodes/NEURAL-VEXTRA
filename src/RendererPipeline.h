#pragma once
#include "VulkanDevice.h"
#include "../Utils/FileUtils.h"
class RendererPipeline
{
private:
	VulkanDevice *VDevice;
	VkRenderPass renderPass = VK_NULL_HANDLE;
	VkPipelineLayout pipeLineLayout;
	VkPipeline graphicsPipeLine;
	VkShaderModule vertShaderModule;
	VkShaderModule fragShaderModule;
	FileUtils readFile;
public:
	RendererPipeline(VulkanDevice* device);
	~RendererPipeline();
	void CreateRenderPass();
	VkRenderPass GetRenderPass() const { return renderPass; };
	const std::vector<VkImage>& GetSwapchainImages() const {
		return VDevice->GetSwapchainImages();
	}
	void CreateGraphicsPipeline();
	VkShaderModule CreateShaderModule(const std::vector<char>& code);
};

