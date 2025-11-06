#pragma once
#include "config.h"
class NeuralComputePipeLine
{
public:
	VkPipeline pipeline;
	VkPipelineLayout layout;
	VkShaderModule computeShader;
	void CreateNeuralComputePipline(VkDevice &device, const std::string &shaderPath);
};

