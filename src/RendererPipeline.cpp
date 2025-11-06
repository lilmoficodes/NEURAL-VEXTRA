#include "RendererPipeline.h"
RendererPipeline::RendererPipeline(VulkanDevice *device) : VDevice(device) {
}
void RendererPipeline::CreateRenderPass() {

};
RendererPipeline::~RendererPipeline() {
	vkDestroyPipeline(VDevice->GetLogicalDevice(), graphicsPipeLine, nullptr);
	vkDestroyPipelineLayout(VDevice->GetLogicalDevice(), pipeLineLayout, nullptr);
	vkDestroyRenderPass(VDevice->GetLogicalDevice(), renderPass, nullptr);
}