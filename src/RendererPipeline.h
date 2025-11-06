#pragma once
#include "VulkanDevice.h"
class RendererPipeline
{
private:
	VulkanDevice *VDevice;
	VkRenderPass renderPass;
	VkPipelineLayout pipeLineLayout;
	VkPipeline graphicsPipeLine;
public:
	RendererPipeline(VulkanDevice* device);
	~RendererPipeline();
	void CreateRenderPass();
};

