#include "RendererPipeline.h"
#include "../Utils/ErrorToast.h"
RendererPipeline::RendererPipeline(VulkanDevice* device) : VDevice(device) {
 
};

void RendererPipeline::CreateRenderPass() {
    // All works are internal since its void
    
    // it defines how image should be displayed on the screen with colors
    VkAttachmentDescription colorAttachment{};
    colorAttachment.format = VDevice->GetSwapchainImageFormat();
    colorAttachment.samples = VK_SAMPLE_COUNT_1_BIT;
    colorAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
    colorAttachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    colorAttachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
    colorAttachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
    colorAttachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    colorAttachment.finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;

    VkAttachmentReference colorAttachmentRef{};
    colorAttachmentRef.attachment = 0;
    colorAttachmentRef.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

    VkSubpassDescription subpass{};
    subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
    subpass.colorAttachmentCount = 1;
    subpass.pColorAttachments = &colorAttachmentRef;

    // Optional subpass dependency to handle layout transitions properly
    VkSubpassDependency dependency{};
    dependency.srcSubpass = VK_SUBPASS_EXTERNAL;
    dependency.dstSubpass = 0;
    dependency.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
    dependency.srcAccessMask = 0;
    dependency.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
    dependency.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;

    VkRenderPassCreateInfo renderPassInfo{}; // main of all for render pass cuz it takes all struct params we made so far
    renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
    renderPassInfo.attachmentCount = 1;
    renderPassInfo.pAttachments = &colorAttachment;
    renderPassInfo.subpassCount = 1;
    renderPassInfo.pSubpasses = &subpass;
    renderPassInfo.dependencyCount = 1;
    renderPassInfo.pDependencies = &dependency;

    if (vkCreateRenderPass(VDevice->GetLogicalDevice(), &renderPassInfo, nullptr, &this->renderPass) != VK_SUCCESS) {
        throw std::runtime_error("Failed to create render pass!");
    }

    std::cout << "\033[32mRender pass created successfully!\033[0m\n";
}


VkShaderModule RendererPipeline::CreateShaderModule(const std::vector<char>& spvFilePath)
{
    ErrorToast toast;
    // CreateShaderModule() takes your compiled shader bytecode (.spv file) and tells Vulkan:
   // “Load this shader into the GPU so it can be used in the graphics pipeline.”

    VkShaderModuleCreateInfo createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
    createInfo.codeSize = spvFilePath.size();
    createInfo.pCode = reinterpret_cast<const uint32_t*>(spvFilePath.data());

    VkShaderModule shaderModule;
    if (vkCreateShaderModule(VDevice->GetLogicalDevice(), &createInfo, nullptr, &shaderModule) != VK_SUCCESS) {
        toast.ShowGLFWToast("Failed to create shader module!");
        throw std::runtime_error("Failed to create shader module!");
    }
    return shaderModule;
};
void RendererPipeline::CreateGraphicsPipeline() {
    // --- Load and create shader modules ---
    std::vector<char> vertShaderCode = readFile.readFile("src/shaders/vert.spv");
    std::vector<char> fragShaderCode = readFile.readFile("src/shaders/frag.spv");
    vertShaderModule = CreateShaderModule(vertShaderCode);
    fragShaderModule = CreateShaderModule(fragShaderCode);

    VkPipelineShaderStageCreateInfo vertShaderStageInfo{};
    vertShaderStageInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    vertShaderStageInfo.stage = VK_SHADER_STAGE_VERTEX_BIT;
    vertShaderStageInfo.module = vertShaderModule;
    vertShaderStageInfo.pName = "main";

    VkPipelineShaderStageCreateInfo fragShaderStageInfo{};
    fragShaderStageInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    fragShaderStageInfo.stage = VK_SHADER_STAGE_FRAGMENT_BIT;
    fragShaderStageInfo.module = fragShaderModule;
    fragShaderStageInfo.pName = "main";

    VkPipelineShaderStageCreateInfo shaderStages[] = { vertShaderStageInfo, fragShaderStageInfo };

    // --- Vertex input (empty for now) ---
    VkPipelineVertexInputStateCreateInfo vertexInputInfo{};
    vertexInputInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
    // If you have no vertex attributes yet, set counts to 0 and ptrs to nullptr explicitly:
    vertexInputInfo.vertexBindingDescriptionCount = 0;
    vertexInputInfo.pVertexBindingDescriptions = nullptr;
    vertexInputInfo.vertexAttributeDescriptionCount = 0;
    vertexInputInfo.pVertexAttributeDescriptions = nullptr;

    // --- Input assembly ---
    VkPipelineInputAssemblyStateCreateInfo inputAssembly{};
    inputAssembly.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
    inputAssembly.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    inputAssembly.primitiveRestartEnable = VK_FALSE;

    // --- Viewport & Scissor (static) ---
    VkViewport viewport{};
    viewport.x = 0.0f;
    viewport.y = 0.0f;
    viewport.width = static_cast<float>(VDevice->GetSwapchainExtent().width);
    viewport.height = static_cast<float>(VDevice->GetSwapchainExtent().height);
    viewport.minDepth = 0.0f;
    viewport.maxDepth = 1.0f;

    VkRect2D scissor{};
    scissor.offset = { 0, 0 };
    scissor.extent = VDevice->GetSwapchainExtent();

    VkPipelineViewportStateCreateInfo viewportState{};
    viewportState.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
    viewportState.viewportCount = 1;
    viewportState.pViewports = &viewport;
    viewportState.scissorCount = 1;
    viewportState.pScissors = &scissor;

    // --- Rasterizer ---
    VkPipelineRasterizationStateCreateInfo rasterizer{};
    rasterizer.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
    rasterizer.depthClampEnable = VK_FALSE;
    rasterizer.rasterizerDiscardEnable = VK_FALSE;
    rasterizer.polygonMode = VK_POLYGON_MODE_FILL;
    rasterizer.lineWidth = 1.0f;
    rasterizer.cullMode = VK_CULL_MODE_BACK_BIT;
    rasterizer.frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE;
    rasterizer.depthBiasEnable = VK_FALSE;

    // --- Multisampling ---
    VkPipelineMultisampleStateCreateInfo multisampling{};
    multisampling.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
    multisampling.sampleShadingEnable = VK_FALSE;
    multisampling.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;

    // --- Color blending ---
    VkPipelineColorBlendAttachmentState colorBlendAttachment{};
    colorBlendAttachment.colorWriteMask =
        VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT |
        VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
    colorBlendAttachment.blendEnable = VK_FALSE;

    VkPipelineColorBlendStateCreateInfo colorBlending{};
    colorBlending.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
    colorBlending.logicOpEnable = VK_FALSE;
    colorBlending.logicOp = VK_LOGIC_OP_COPY; // ignored if logicOpEnable == VK_FALSE
    colorBlending.attachmentCount = 1;
    colorBlending.pAttachments = &colorBlendAttachment;
    colorBlending.blendConstants[0] = 0.0f;
    colorBlending.blendConstants[1] = 0.0f;
    colorBlending.blendConstants[2] = 0.0f;
    colorBlending.blendConstants[3] = 0.0f;

    // --- Pipeline layout (create BEFORE vkCreateGraphicsPipelines) ---
    VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
    pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    pipelineLayoutInfo.setLayoutCount = 0;            // optional: descriptor set layouts
    pipelineLayoutInfo.pSetLayouts = nullptr;
    pipelineLayoutInfo.pushConstantRangeCount = 0;   // optional
    pipelineLayoutInfo.pPushConstantRanges = nullptr;

    if (vkCreatePipelineLayout(VDevice->GetLogicalDevice(), &pipelineLayoutInfo, nullptr, &pipeLineLayout) != VK_SUCCESS) {
        throw std::runtime_error("Failed to create pipeline layout!");
    }

    // --- Graphics pipeline create info ---
    VkGraphicsPipelineCreateInfo pipelineInfo{};
    pipelineInfo.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
    pipelineInfo.stageCount = 2;
    pipelineInfo.pStages = shaderStages;
    pipelineInfo.pVertexInputState = &vertexInputInfo;
    pipelineInfo.pInputAssemblyState = &inputAssembly;
    pipelineInfo.pViewportState = &viewportState;
    pipelineInfo.pRasterizationState = &rasterizer;
    pipelineInfo.pMultisampleState = &multisampling;
    pipelineInfo.pDepthStencilState = nullptr; // set if you add depth buffer
    pipelineInfo.pColorBlendState = &colorBlending;
    pipelineInfo.pDynamicState = nullptr; // set if using dynamic states
    pipelineInfo.layout = pipeLineLayout;
    pipelineInfo.renderPass = renderPass; // renderPass must exist (CreateRenderPass called earlier)
    pipelineInfo.subpass = 0;
    pipelineInfo.basePipelineHandle = VK_NULL_HANDLE;
    pipelineInfo.basePipelineIndex = -1;

    if (vkCreateGraphicsPipelines(VDevice->GetLogicalDevice(), VK_NULL_HANDLE, 1, &pipelineInfo, nullptr, &graphicsPipeLine) != VK_SUCCESS) {
        throw std::runtime_error("Failed to create graphics pipeline!");
    }

    std::cout << "\033[32mGraphics pipeline created successfully!\033[0m\n";

    // --- Cleanup shader modules ---
    vkDestroyShaderModule(VDevice->GetLogicalDevice(), fragShaderModule, nullptr);
    vkDestroyShaderModule(VDevice->GetLogicalDevice(), vertShaderModule, nullptr);
}


RendererPipeline::~RendererPipeline()
{
    if (!VDevice) {
        std::cout << "[RendererPipeline] VDevice not found, skipping destruction.\n";
        return;
    }

    VkDevice device = VDevice->GetLogicalDevice();
    if (device == VK_NULL_HANDLE) {
        std::cout << "[RendererPipeline] Logical device invalid, skipping destruction.\n";
        return;
    }

    if (graphicsPipeLine != VK_NULL_HANDLE) {
        vkDestroyPipeline(device, this->graphicsPipeLine, nullptr);
        graphicsPipeLine = VK_NULL_HANDLE;
        std::cout << "[RendererPipeline] graphicsPipeLine destroyed.\n";
    }

    if (pipeLineLayout != VK_NULL_HANDLE) {
        vkDestroyPipelineLayout(device, this->pipeLineLayout, nullptr);
        pipeLineLayout = VK_NULL_HANDLE;
        std::cout << "[RendererPipeline] pipeLineLayout destroyed.\n";
    }

    if (renderPass != VK_NULL_HANDLE) {
        vkDestroyRenderPass(device,this->renderPass, nullptr);
        renderPass = VK_NULL_HANDLE;
        std::cout << "[RendererPipeline] RenderPass destroyed.\n";
    }
}


