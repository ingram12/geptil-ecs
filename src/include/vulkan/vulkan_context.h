#pragma once

#include <stdint.h>
#include <vulkan/vulkan.h>
#include <GLFW/glfw3.h>
#include "../core_types.h"
#include <stdio.h>
#include "../../../external/cglm/include/cglm/cglm.h"

typedef struct VertexSolid {
    f32 pos[3];
    u32 color;
} VertexSolid;

typedef struct VertexTex {
    f32 pos[3];
    f32 uv[2];
} VertexTex;

typedef struct VertexPBR {
    f32 pos[3];
    f32 normal[3];
    f32 tangent[4];
    f32 uv[2];
} VertexPBR;

typedef struct {
    u32 graphicsFamily;
    u32 transferFamily;
    bool hasTransfer;
} QueueFamilyIndices;

typedef struct Vertex {
    f32 pos[3];
    f32 color[3];
} Vertex;

typedef struct CameraUBO {
    mat4 view_proj;
} CameraUBO;

typedef struct TextureArray {
    u32 count;
    u32 width;
    u32 height;
    VkFormat format;

    VkImage image;
    VkDeviceMemory memory;
    VkImageView image_view;
    VkSampler sampler;

    VkDescriptorSetLayout descriptor_set_layout;
    VkDescriptorSet descriptor_set;
} TextureArray;

typedef struct {
    u32 width;
    u32 height;
    VkInstance instance;
    VkPhysicalDevice physicalDevice;
    VkDevice device;
    VkSurfaceKHR surface;
    VkSwapchainKHR swapchain;
    VkFormat swapchainImageFormat;
    VkExtent2D swapchainExtent;
    u32 imageCount;
    VkImage* swapchainImages;
    VkImageView* swapchainImageViews;
    VkFramebuffer* swapchainFramebuffers;
    QueueFamilyIndices queueFamilyIndices;
    u32 graphicsQueueFamily;
    VkQueue graphicsQueue;
    VkQueue presentQueue;
    VkRenderPass renderPass;
    VkPipelineLayout pipelineLayout;
    VkPipeline graphicsPipeline;
    VkCommandPool commandPool;
    VkCommandBuffer* commandBuffers;
    GLFWwindow* window;

    VkSemaphore* imageAvailableSemaphores;
    VkSemaphore* renderFinishedSemaphores;
    VkFence* inFlightFences;
    u32 maxFramesInFlight;
    u32 currentFrame;

    // TODO: Remove these
    int vertices_size;
    Vertex* vertices;
    int indices_size;
    u32* indices;
    VkBuffer vertexBuffer;
    VkDeviceMemory vertexBufferMemory;
    VkBuffer indexBuffer;
    VkDeviceMemory indexBufferMemory;
    // ---------------------------------

    VkBuffer*       cameraUniformBuffers;
    VkDeviceMemory* cameraUniformBuffersMemory;
    void**          cameraUniformBuffersMapped;
    VkDescriptorSet* cameraDescriptorSets;
    VkDescriptorSetLayout cameraDescriptorSetLayout;

    VkDescriptorPool descriptorPool;


    TextureArray albedo128Array;
    TextureArray albedo512Array;
    TextureArray albedo1024Array;
    TextureArray albedo2048Array;

    TextureArray normal128Array;
    TextureArray normal512Array;

    TextureArray metallic128Array;
    TextureArray metallic512Array;

    TextureArray roughness128Array;
    TextureArray roughness512Array;

    TextureArray ao128Array;
    TextureArray ao512Array;

    // --- Ресурсы для Resource Loader ---
    u32 transferQueueFamily;        // Индекс семейства очереди трансфера
    VkQueue transferQueue;          // Сама очередь (может совпадать с графической, если нет выделенной)
    
    // Staging Buffer (один большой на весь лоадер)
    VkBuffer stagingBuffer;
    VkDeviceMemory stagingBufferMemory;
    void* stagingBufferMapped;      // Сразу замапим его для воркера
    u64 stagingBufferSize;          // Например, 128 или 256 МБ
    
    // Command Pool для воркера (ВАЖНО: Pool нельзя делить между потоками)
    VkCommandPool loaderCommandPool;

    // ------------------------------------
    uint32_t vertexCount;
    uint32_t indexCount;
    VkBuffer VertexSolidBuffer;
    VkDeviceMemory VertexSolidBufferMemory;
    VkBuffer VertexTexBuffer;
    VkDeviceMemory VertexTexBufferMemory;
    VkBuffer VertexPBRBuffer;
    VkDeviceMemory VertexPBRBufferMemory;
    // ------------------------------------

    VkBuffer indexGlobalBuffer;
    VkDeviceMemory indexGlobalBufferMemory;
} Geptil_VulkanContext;
