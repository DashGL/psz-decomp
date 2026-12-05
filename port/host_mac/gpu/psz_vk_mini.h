/* Minimal Khronos Vulkan 1.0 C ABI declarations (zero build-time Vulkan SDK dependency).
 * Every struct layout, enum value, and calling convention matches official vulkan_core.h.
 */
#ifndef PSZ_VK_MINI_H
#define PSZ_VK_MINI_H

#include <stddef.h>
#include <stdint.h>

#ifdef _WIN32
#define VKAPI_ATTR
#define VKAPI_CALL __stdcall
#else
#define VKAPI_ATTR
#define VKAPI_CALL
#endif
#define VKAPI_PTR VKAPI_CALL

typedef uint32_t VkFlags;
typedef uint32_t VkBool32;
typedef uint64_t VkDeviceSize;
typedef uint32_t VkSampleMask;

#define VK_TRUE  1u
#define VK_FALSE 0u
#define VK_WHOLE_SIZE (~0ULL)
#define VK_QUEUE_FAMILY_IGNORED (~0u)
#define VK_SUBPASS_EXTERNAL (~0u)
#define VK_MAKE_VERSION(maj, min, pat) (((uint32_t)(maj) << 22) | ((uint32_t)(min) << 12) | (uint32_t)(pat))

#define VK_DEFINE_HANDLE(obj) typedef struct obj##_T* obj;
#if defined(__LP64__) || defined(_WIN64) || defined(__x86_64__) || defined(__aarch64__)
#define VK_DEFINE_NON_DISPATCHABLE_HANDLE(obj) typedef struct obj##_T* obj;
#else
#define VK_DEFINE_NON_DISPATCHABLE_HANDLE(obj) typedef uint64_t obj;
#endif

VK_DEFINE_HANDLE(VkInstance)
VK_DEFINE_HANDLE(VkPhysicalDevice)
VK_DEFINE_HANDLE(VkDevice)
VK_DEFINE_HANDLE(VkQueue)
VK_DEFINE_HANDLE(VkCommandBuffer)

VK_DEFINE_NON_DISPATCHABLE_HANDLE(VkDeviceMemory)
VK_DEFINE_NON_DISPATCHABLE_HANDLE(VkBuffer)
VK_DEFINE_NON_DISPATCHABLE_HANDLE(VkImage)
VK_DEFINE_NON_DISPATCHABLE_HANDLE(VkImageView)
VK_DEFINE_NON_DISPATCHABLE_HANDLE(VkSampler)
VK_DEFINE_NON_DISPATCHABLE_HANDLE(VkShaderModule)
VK_DEFINE_NON_DISPATCHABLE_HANDLE(VkPipeline)
VK_DEFINE_NON_DISPATCHABLE_HANDLE(VkPipelineLayout)
VK_DEFINE_NON_DISPATCHABLE_HANDLE(VkPipelineCache)
VK_DEFINE_NON_DISPATCHABLE_HANDLE(VkRenderPass)
VK_DEFINE_NON_DISPATCHABLE_HANDLE(VkFramebuffer)
VK_DEFINE_NON_DISPATCHABLE_HANDLE(VkDescriptorSetLayout)
VK_DEFINE_NON_DISPATCHABLE_HANDLE(VkDescriptorPool)
VK_DEFINE_NON_DISPATCHABLE_HANDLE(VkDescriptorSet)
VK_DEFINE_NON_DISPATCHABLE_HANDLE(VkCommandPool)
VK_DEFINE_NON_DISPATCHABLE_HANDLE(VkFence)
VK_DEFINE_NON_DISPATCHABLE_HANDLE(VkSemaphore)

typedef int32_t VkResult;
#define VK_SUCCESS 0

typedef int32_t VkStructureType;
#define VK_STRUCTURE_TYPE_APPLICATION_INFO                         0
#define VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO                     1
#define VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO                 2
#define VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO                       3
#define VK_STRUCTURE_TYPE_SUBMIT_INFO                              4
#define VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO                     5
#define VK_STRUCTURE_TYPE_MAPPED_MEMORY_RANGE                      6
#define VK_STRUCTURE_TYPE_FENCE_CREATE_INFO                        8
#define VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO                       12
#define VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO                        14
#define VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO                   15
#define VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO                16
#define VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO        18
#define VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO  19
#define VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO 20
#define VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO      22
#define VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO 23
#define VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO   24
#define VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO 25
#define VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO   26
#define VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO       27
#define VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO            28
#define VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO              30
#define VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO                      31
#define VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO        32
#define VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO              33
#define VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO             34
#define VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET                     35
#define VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO                  37
#define VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO                  38
#define VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO                 39
#define VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO             40
#define VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO                42
#define VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO                   43
#define VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER                     45

#define VK_INSTANCE_CREATE_ENUMERATE_PORTABILITY_BIT_KHR 0x00000001u

typedef int32_t VkFormat;
#define VK_FORMAT_R8G8B8A8_UNORM     37
#define VK_FORMAT_B8G8R8A8_UNORM     44
#define VK_FORMAT_R32G32_SFLOAT      103
#define VK_FORMAT_R32G32B32A32_SFLOAT 109
#define VK_FORMAT_D32_SFLOAT         126
#define VK_FORMAT_D24_UNORM_S8_UINT  129
#define VK_FORMAT_D32_SFLOAT_S8_UINT 130

typedef int32_t VkImageType;
#define VK_IMAGE_TYPE_2D 1
typedef int32_t VkImageTiling;
#define VK_IMAGE_TILING_OPTIMAL 0
typedef int32_t VkImageLayout;
#define VK_IMAGE_LAYOUT_UNDEFINED                         0
#define VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL          2
#define VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL  3
#define VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL          5
#define VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL              6
#define VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL              7
typedef int32_t VkImageViewType;
#define VK_IMAGE_VIEW_TYPE_2D 1
typedef int32_t VkSharingMode;
#define VK_SHARING_MODE_EXCLUSIVE 0
typedef int32_t VkComponentSwizzle;
#define VK_COMPONENT_SWIZZLE_IDENTITY 0

#define VK_SAMPLE_COUNT_1_BIT 0x00000001u

#define VK_FORMAT_FEATURE_COLOR_ATTACHMENT_BIT         0x00000080u
#define VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT 0x00000200u

#define VK_IMAGE_USAGE_TRANSFER_SRC_BIT              0x00000001u
#define VK_IMAGE_USAGE_TRANSFER_DST_BIT              0x00000002u
#define VK_IMAGE_USAGE_SAMPLED_BIT                   0x00000004u
#define VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT          0x00000010u
#define VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT  0x00000020u

#define VK_IMAGE_ASPECT_COLOR_BIT 0x00000001u
#define VK_IMAGE_ASPECT_DEPTH_BIT 0x00000002u

#define VK_BUFFER_USAGE_TRANSFER_SRC_BIT  0x00000001u
#define VK_BUFFER_USAGE_TRANSFER_DST_BIT  0x00000002u
#define VK_BUFFER_USAGE_VERTEX_BUFFER_BIT 0x00000080u

#define VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT  0x00000001u
#define VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT  0x00000002u
#define VK_MEMORY_PROPERTY_HOST_COHERENT_BIT 0x00000004u
#define VK_MEMORY_PROPERTY_HOST_CACHED_BIT   0x00000008u

#define VK_QUEUE_GRAPHICS_BIT 0x00000001u

#define VK_SHADER_STAGE_VERTEX_BIT   0x00000001u
#define VK_SHADER_STAGE_FRAGMENT_BIT 0x00000010u

#define VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT            0x00000001u
#define VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT        0x00000080u
#define VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT 0x00000400u
#define VK_PIPELINE_STAGE_TRANSFER_BIT               0x00001000u
#define VK_PIPELINE_STAGE_HOST_BIT                   0x00004000u

#define VK_ACCESS_SHADER_READ_BIT           0x00000020u
#define VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT 0x00000100u
#define VK_ACCESS_TRANSFER_READ_BIT         0x00000800u
#define VK_ACCESS_TRANSFER_WRITE_BIT        0x00001000u
#define VK_ACCESS_HOST_READ_BIT             0x00002000u

#define VK_FILTER_NEAREST 0
#define VK_SAMPLER_MIPMAP_MODE_NEAREST 0
#define VK_SAMPLER_ADDRESS_MODE_REPEAT          0
#define VK_SAMPLER_ADDRESS_MODE_MIRRORED_REPEAT 1
#define VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE   2
#define VK_BORDER_COLOR_FLOAT_TRANSPARENT_BLACK 0
#define VK_COMPARE_OP_NEVER          0
#define VK_COMPARE_OP_LESS_EQUAL     3

#define VK_VERTEX_INPUT_RATE_VERTEX 0
#define VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST 3
#define VK_POLYGON_MODE_FILL 0
#define VK_CULL_MODE_NONE 0u
#define VK_FRONT_FACE_COUNTER_CLOCKWISE 0
#define VK_LOGIC_OP_COPY 3
#define VK_BLEND_FACTOR_ONE                 1
#define VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA 7
#define VK_BLEND_OP_ADD 0
#define VK_COLOR_COMPONENT_R_BIT 1u
#define VK_COLOR_COMPONENT_G_BIT 2u
#define VK_COLOR_COMPONENT_B_BIT 4u
#define VK_COLOR_COMPONENT_A_BIT 8u
#define VK_DYNAMIC_STATE_VIEWPORT 0
#define VK_DYNAMIC_STATE_SCISSOR  1

#define VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER 1
#define VK_ATTACHMENT_LOAD_OP_CLEAR     1
#define VK_ATTACHMENT_LOAD_OP_DONT_CARE 2
#define VK_ATTACHMENT_STORE_OP_STORE     0
#define VK_ATTACHMENT_STORE_OP_DONT_CARE 1
#define VK_PIPELINE_BIND_POINT_GRAPHICS 0
#define VK_SUBPASS_CONTENTS_INLINE 0
#define VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT 0x00000002u
#define VK_COMMAND_BUFFER_LEVEL_PRIMARY 0
#define VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT 0x00000001u

typedef struct { int32_t x, y; } VkOffset2D;
typedef struct { int32_t x, y, z; } VkOffset3D;
typedef struct { uint32_t width, height; } VkExtent2D;
typedef struct { uint32_t width, height, depth; } VkExtent3D;
typedef struct { VkOffset2D offset; VkExtent2D extent; } VkRect2D;
typedef struct { float x, y, width, height, minDepth, maxDepth; } VkViewport;

typedef struct {
    char     extensionName[256];
    uint32_t specVersion;
} VkExtensionProperties;

typedef struct {
    VkStructureType sType;
    const void     *pNext;
    const char     *pApplicationName;
    uint32_t        applicationVersion;
    const char     *pEngineName;
    uint32_t        engineVersion;
    uint32_t        apiVersion;
} VkApplicationInfo;

typedef struct {
    VkStructureType          sType;
    const void              *pNext;
    VkFlags                  flags;
    const VkApplicationInfo *pApplicationInfo;
    uint32_t                 enabledLayerCount;
    const char *const       *ppEnabledLayerNames;
    uint32_t                 enabledExtensionCount;
    const char *const       *ppEnabledExtensionNames;
} VkInstanceCreateInfo;

typedef struct {
    VkFlags    queueFlags;
    uint32_t   queueCount;
    uint32_t   timestampValidBits;
    VkExtent3D minImageTransferGranularity;
} VkQueueFamilyProperties;

typedef struct {
    VkFlags linearTilingFeatures;
    VkFlags optimalTilingFeatures;
    VkFlags bufferFeatures;
} VkFormatProperties;

typedef struct {
    VkFlags  propertyFlags;
    uint32_t heapIndex;
} VkMemoryType;

typedef struct {
    VkDeviceSize size;
    VkFlags      flags;
} VkMemoryHeap;

typedef struct {
    uint32_t     memoryTypeCount;
    VkMemoryType memoryTypes[32];
    uint32_t     memoryHeapCount;
    VkMemoryHeap memoryHeaps[16];
} VkPhysicalDeviceMemoryProperties;

typedef struct {
    VkStructureType sType;
    const void     *pNext;
    VkFlags         flags;
    uint32_t        queueFamilyIndex;
    uint32_t        queueCount;
    const float    *pQueuePriorities;
} VkDeviceQueueCreateInfo;

typedef struct {
    VkStructureType                sType;
    const void                    *pNext;
    VkFlags                        flags;
    uint32_t                       queueCreateInfoCount;
    const VkDeviceQueueCreateInfo *pQueueCreateInfos;
    uint32_t                       enabledLayerCount;
    const char *const             *ppEnabledLayerNames;
    uint32_t                       enabledExtensionCount;
    const char *const             *ppEnabledExtensionNames;
    const void                    *pEnabledFeatures;
} VkDeviceCreateInfo;

typedef struct {
    VkDeviceSize size;
    VkDeviceSize alignment;
    uint32_t     memoryTypeBits;
} VkMemoryRequirements;

typedef struct {
    VkStructureType sType;
    const void     *pNext;
    VkDeviceSize    allocationSize;
    uint32_t        memoryTypeIndex;
} VkMemoryAllocateInfo;

typedef struct {
    VkStructureType sType;
    const void     *pNext;
    VkDeviceMemory  memory;
    VkDeviceSize    offset;
    VkDeviceSize    size;
} VkMappedMemoryRange;

typedef struct {
    VkStructureType sType;
    const void     *pNext;
    VkFlags         flags;
    VkDeviceSize    size;
    VkFlags         usage;
    VkSharingMode   sharingMode;
    uint32_t        queueFamilyIndexCount;
    const uint32_t *pQueueFamilyIndices;
} VkBufferCreateInfo;

typedef struct {
    VkStructureType sType;
    const void     *pNext;
    VkFlags         flags;
    VkImageType     imageType;
    VkFormat        format;
    VkExtent3D      extent;
    uint32_t        mipLevels;
    uint32_t        arrayLayers;
    VkFlags         samples;
    VkImageTiling   tiling;
    VkFlags         usage;
    VkSharingMode   sharingMode;
    uint32_t        queueFamilyIndexCount;
    const uint32_t *pQueueFamilyIndices;
    VkImageLayout   initialLayout;
} VkImageCreateInfo;

typedef struct {
    VkComponentSwizzle r, g, b, a;
} VkComponentMapping;

typedef struct {
    VkFlags  aspectMask;
    uint32_t baseMipLevel;
    uint32_t levelCount;
    uint32_t baseArrayLayer;
    uint32_t layerCount;
} VkImageSubresourceRange;

typedef struct {
    VkFlags  aspectMask;
    uint32_t mipLevel;
    uint32_t baseArrayLayer;
    uint32_t layerCount;
} VkImageSubresourceLayers;

typedef struct {
    VkStructureType         sType;
    const void             *pNext;
    VkFlags                 flags;
    VkImage                 image;
    VkImageViewType         viewType;
    VkFormat                format;
    VkComponentMapping      components;
    VkImageSubresourceRange subresourceRange;
} VkImageViewCreateInfo;

typedef struct {
    VkStructureType sType;
    const void     *pNext;
    VkFlags         flags;
    int32_t         magFilter;
    int32_t         minFilter;
    int32_t         mipmapMode;
    int32_t         addressModeU;
    int32_t         addressModeV;
    int32_t         addressModeW;
    float           mipLodBias;
    VkBool32        anisotropyEnable;
    float           maxAnisotropy;
    VkBool32        compareEnable;
    int32_t         compareOp;
    float           minLod;
    float           maxLod;
    int32_t         borderColor;
    VkBool32        unnormalizedCoordinates;
} VkSamplerCreateInfo;

typedef struct {
    VkStructureType sType;
    const void     *pNext;
    VkFlags         flags;
    size_t          codeSize;
    const uint32_t *pCode;
} VkShaderModuleCreateInfo;

typedef struct {
    uint32_t         binding;
    int32_t          descriptorType;
    uint32_t         descriptorCount;
    VkFlags          stageFlags;
    const VkSampler *pImmutableSamplers;
} VkDescriptorSetLayoutBinding;

typedef struct {
    VkStructureType                     sType;
    const void                         *pNext;
    VkFlags                             flags;
    uint32_t                            bindingCount;
    const VkDescriptorSetLayoutBinding *pBindings;
} VkDescriptorSetLayoutCreateInfo;

typedef struct {
    int32_t  type;
    uint32_t descriptorCount;
} VkDescriptorPoolSize;

typedef struct {
    VkStructureType             sType;
    const void                 *pNext;
    VkFlags                     flags;
    uint32_t                    maxSets;
    uint32_t                    poolSizeCount;
    const VkDescriptorPoolSize *pPoolSizes;
} VkDescriptorPoolCreateInfo;

typedef struct {
    VkStructureType              sType;
    const void                  *pNext;
    VkDescriptorPool             descriptorPool;
    uint32_t                     descriptorSetCount;
    const VkDescriptorSetLayout *pSetLayouts;
} VkDescriptorSetAllocateInfo;

typedef struct {
    VkSampler     sampler;
    VkImageView   imageView;
    VkImageLayout imageLayout;
} VkDescriptorImageInfo;

typedef struct {
    VkStructureType              sType;
    const void                  *pNext;
    VkDescriptorSet              dstSet;
    uint32_t                     dstBinding;
    uint32_t                     dstArrayElement;
    uint32_t                     descriptorCount;
    int32_t                      descriptorType;
    const VkDescriptorImageInfo *pImageInfo;
    const void                  *pBufferInfo;
    const void                  *pTexelBufferView;
} VkWriteDescriptorSet;

typedef struct {
    VkStructureType              sType;
    const void                  *pNext;
    VkFlags                      flags;
    uint32_t                     setLayoutCount;
    const VkDescriptorSetLayout *pSetLayouts;
    uint32_t                     pushConstantRangeCount;
    const void                  *pPushConstantRanges;
} VkPipelineLayoutCreateInfo;

typedef struct {
    VkFlags       flags;
    VkFormat      format;
    VkFlags       samples;
    int32_t       loadOp;
    int32_t       storeOp;
    int32_t       stencilLoadOp;
    int32_t       stencilStoreOp;
    VkImageLayout initialLayout;
    VkImageLayout finalLayout;
} VkAttachmentDescription;

typedef struct {
    uint32_t      attachment;
    VkImageLayout layout;
} VkAttachmentReference;

typedef struct {
    VkFlags                      flags;
    int32_t                      pipelineBindPoint;
    uint32_t                     inputAttachmentCount;
    const VkAttachmentReference *pInputAttachments;
    uint32_t                     colorAttachmentCount;
    const VkAttachmentReference *pColorAttachments;
    const VkAttachmentReference *pResolveAttachments;
    const VkAttachmentReference *pDepthStencilAttachment;
    uint32_t                     preserveAttachmentCount;
    const uint32_t              *pPreserveAttachments;
} VkSubpassDescription;

typedef struct {
    uint32_t srcSubpass;
    uint32_t dstSubpass;
    VkFlags  srcStageMask;
    VkFlags  dstStageMask;
    VkFlags  srcAccessMask;
    VkFlags  dstAccessMask;
    VkFlags  dependencyFlags;
} VkSubpassDependency;

typedef struct {
    VkStructureType                sType;
    const void                    *pNext;
    VkFlags                        flags;
    uint32_t                       attachmentCount;
    const VkAttachmentDescription *pAttachments;
    uint32_t                       subpassCount;
    const VkSubpassDescription    *pSubpasses;
    uint32_t                       dependencyCount;
    const VkSubpassDependency     *pDependencies;
} VkRenderPassCreateInfo;

typedef struct {
    VkStructureType    sType;
    const void        *pNext;
    VkFlags            flags;
    VkRenderPass       renderPass;
    uint32_t           attachmentCount;
    const VkImageView *pAttachments;
    uint32_t           width;
    uint32_t           height;
    uint32_t           layers;
} VkFramebufferCreateInfo;

typedef struct {
    VkStructureType sType;
    const void     *pNext;
    VkFlags         flags;
    VkFlags         stage;
    VkShaderModule  module;
    const char     *pName;
    const void     *pSpecializationInfo;
} VkPipelineShaderStageCreateInfo;

typedef struct {
    uint32_t binding;
    uint32_t stride;
    int32_t  inputRate;
} VkVertexInputBindingDescription;

typedef struct {
    uint32_t location;
    uint32_t binding;
    VkFormat format;
    uint32_t offset;
} VkVertexInputAttributeDescription;

typedef struct {
    VkStructureType                          sType;
    const void                              *pNext;
    VkFlags                                  flags;
    uint32_t                                 vertexBindingDescriptionCount;
    const VkVertexInputBindingDescription   *pVertexBindingDescriptions;
    uint32_t                                 vertexAttributeDescriptionCount;
    const VkVertexInputAttributeDescription *pVertexAttributeDescriptions;
} VkPipelineVertexInputStateCreateInfo;

typedef struct {
    VkStructureType sType;
    const void     *pNext;
    VkFlags         flags;
    int32_t         topology;
    VkBool32        primitiveRestartEnable;
} VkPipelineInputAssemblyStateCreateInfo;

typedef struct {
    VkStructureType   sType;
    const void       *pNext;
    VkFlags           flags;
    uint32_t          viewportCount;
    const VkViewport *pViewports;
    uint32_t          scissorCount;
    const VkRect2D   *pScissors;
} VkPipelineViewportStateCreateInfo;

typedef struct {
    VkStructureType sType;
    const void     *pNext;
    VkFlags         flags;
    VkBool32        depthClampEnable;
    VkBool32        rasterizerDiscardEnable;
    int32_t         polygonMode;
    VkFlags         cullMode;
    int32_t         frontFace;
    VkBool32        depthBiasEnable;
    float           depthBiasConstantFactor;
    float           depthBiasClamp;
    float           depthBiasSlopeFactor;
    float           lineWidth;
} VkPipelineRasterizationStateCreateInfo;

typedef struct {
    VkStructureType     sType;
    const void         *pNext;
    VkFlags             flags;
    VkFlags             rasterizationSamples;
    VkBool32            sampleShadingEnable;
    float               minSampleShading;
    const VkSampleMask *pSampleMask;
    VkBool32            alphaToCoverageEnable;
    VkBool32            alphaToOneEnable;
} VkPipelineMultisampleStateCreateInfo;

typedef struct {
    int32_t  failOp, passOp, depthFailOp, compareOp;
    uint32_t compareMask, writeMask, reference;
} VkStencilOpState;

typedef struct {
    VkStructureType  sType;
    const void      *pNext;
    VkFlags          flags;
    VkBool32         depthTestEnable;
    VkBool32         depthWriteEnable;
    int32_t          depthCompareOp;
    VkBool32         depthBoundsTestEnable;
    VkBool32         stencilTestEnable;
    VkStencilOpState front;
    VkStencilOpState back;
    float            minDepthBounds;
    float            maxDepthBounds;
} VkPipelineDepthStencilStateCreateInfo;

typedef struct {
    VkBool32 blendEnable;
    int32_t  srcColorBlendFactor;
    int32_t  dstColorBlendFactor;
    int32_t  colorBlendOp;
    int32_t  srcAlphaBlendFactor;
    int32_t  dstAlphaBlendFactor;
    int32_t  alphaBlendOp;
    VkFlags  colorWriteMask;
} VkPipelineColorBlendAttachmentState;

typedef struct {
    VkStructureType                            sType;
    const void                                *pNext;
    VkFlags                                    flags;
    VkBool32                                   logicOpEnable;
    int32_t                                    logicOp;
    uint32_t                                   attachmentCount;
    const VkPipelineColorBlendAttachmentState *pAttachments;
    float                                      blendConstants[4];
} VkPipelineColorBlendStateCreateInfo;

typedef struct {
    VkStructureType sType;
    const void     *pNext;
    VkFlags         flags;
    uint32_t        dynamicStateCount;
    const int32_t  *pDynamicStates;
} VkPipelineDynamicStateCreateInfo;

typedef struct {
    VkStructureType                               sType;
    const void                                   *pNext;
    VkFlags                                       flags;
    uint32_t                                      stageCount;
    const VkPipelineShaderStageCreateInfo        *pStages;
    const VkPipelineVertexInputStateCreateInfo   *pVertexInputState;
    const VkPipelineInputAssemblyStateCreateInfo *pInputAssemblyState;
    const void                                   *pTessellationState;
    const VkPipelineViewportStateCreateInfo      *pViewportState;
    const VkPipelineRasterizationStateCreateInfo *pRasterizationState;
    const VkPipelineMultisampleStateCreateInfo   *pMultisampleState;
    const VkPipelineDepthStencilStateCreateInfo  *pDepthStencilState;
    const VkPipelineColorBlendStateCreateInfo    *pColorBlendState;
    const VkPipelineDynamicStateCreateInfo       *pDynamicState;
    VkPipelineLayout                              layout;
    VkRenderPass                                  renderPass;
    uint32_t                                      subpass;
    VkPipeline                                    basePipelineHandle;
    int32_t                                       basePipelineIndex;
} VkGraphicsPipelineCreateInfo;

typedef struct {
    VkStructureType sType;
    const void     *pNext;
    VkFlags         flags;
    uint32_t        queueFamilyIndex;
} VkCommandPoolCreateInfo;

typedef struct {
    VkStructureType sType;
    const void     *pNext;
    VkCommandPool   commandPool;
    int32_t         level;
    uint32_t        commandBufferCount;
} VkCommandBufferAllocateInfo;

typedef struct {
    VkStructureType sType;
    const void     *pNext;
    VkFlags         flags;
    const void     *pInheritanceInfo;
} VkCommandBufferBeginInfo;

typedef union {
    float    float32[4];
    int32_t  int32[4];
    uint32_t uint32[4];
} VkClearColorValue;

typedef struct {
    float    depth;
    uint32_t stencil;
} VkClearDepthStencilValue;

typedef union {
    VkClearColorValue        color;
    VkClearDepthStencilValue depthStencil;
} VkClearValue;

typedef struct {
    VkStructureType     sType;
    const void         *pNext;
    VkRenderPass        renderPass;
    VkFramebuffer       framebuffer;
    VkRect2D            renderArea;
    uint32_t            clearValueCount;
    const VkClearValue *pClearValues;
} VkRenderPassBeginInfo;

typedef struct {
    VkStructureType         sType;
    const void             *pNext;
    VkFlags                 srcAccessMask;
    VkFlags                 dstAccessMask;
    VkImageLayout           oldLayout;
    VkImageLayout           newLayout;
    uint32_t                srcQueueFamilyIndex;
    uint32_t                dstQueueFamilyIndex;
    VkImage                 image;
    VkImageSubresourceRange subresourceRange;
} VkImageMemoryBarrier;

typedef struct {
    VkDeviceSize             bufferOffset;
    uint32_t                 bufferRowLength;
    uint32_t                 bufferImageHeight;
    VkImageSubresourceLayers imageSubresource;
    VkOffset3D               imageOffset;
    VkExtent3D               imageExtent;
} VkBufferImageCopy;

typedef struct {
    VkStructureType sType;
    const void     *pNext;
    VkFlags         flags;
} VkFenceCreateInfo;

typedef struct {
    VkStructureType        sType;
    const void            *pNext;
    uint32_t               waitSemaphoreCount;
    const VkSemaphore     *pWaitSemaphores;
    const VkFlags         *pWaitDstStageMask;
    uint32_t               commandBufferCount;
    const VkCommandBuffer *pCommandBuffers;
    uint32_t               signalSemaphoreCount;
    const VkSemaphore     *pSignalSemaphores;
} VkSubmitInfo;

typedef void (VKAPI_PTR *PFN_vkVoidFunction)(void);
typedef PFN_vkVoidFunction (VKAPI_PTR *PFN_vkGetInstanceProcAddr)(VkInstance, const char *);

#endif /* PSZ_VK_MINI_H */
