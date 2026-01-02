#include "../../logger/logger.h"
#include "../vulkan_context.h"
#include "vulkan_sync.h"
#include <stdlib.h>

void destroy_swapchain(Geptil_VulkanContext* ctx) {
    if (!ctx || !ctx->device) return;

    if (ctx->swapchainFramebuffers) {
        for (u32 i = 0; i < ctx->imageCount; i++) {
            if (ctx->swapchainFramebuffers[i]) {
                vkDestroyFramebuffer(ctx->device, ctx->swapchainFramebuffers[i], NULL);
            }
        }
        free(ctx->swapchainFramebuffers);
        ctx->swapchainFramebuffers = NULL;
    }

    if (ctx->swapchainImageViews) {
        for (u32 i = 0; i < ctx->imageCount; i++) {
            if (ctx->swapchainImageViews[i]) {
                vkDestroyImageView(ctx->device, ctx->swapchainImageViews[i], NULL);
            }
        }
        free(ctx->swapchainImageViews);
        ctx->swapchainImageViews = NULL;
    }

    if (ctx->swapchainImages) {
        free(ctx->swapchainImages);
        ctx->swapchainImages = NULL;
    }

    if (ctx->swapchain) {
        vkDestroySwapchainKHR(ctx->device, ctx->swapchain, NULL);
        ctx->swapchain = VK_NULL_HANDLE;
    }

    LOG_INFO("Swapchain destroyed");
}

void destroyCameraResources(Geptil_VulkanContext* ctx) {
    if (!ctx) return;

    if (ctx->cameraUniformBuffersMapped) {
        // Unmap memory для всех буферов
        for (u32 i = 0; i < ctx->maxFramesInFlight; i++) {
            if (ctx->cameraUniformBuffersMemory[i]) {
                vkUnmapMemory(ctx->device, ctx->cameraUniformBuffersMemory[i]);
            }
        }
        free(ctx->cameraUniformBuffersMapped);
        ctx->cameraUniformBuffersMapped = NULL;
    }

    if (ctx->cameraUniformBuffers) {
        for (u32 i = 0; i < ctx->maxFramesInFlight; i++) {
            if (ctx->cameraUniformBuffers[i]) {
                vkDestroyBuffer(ctx->device, ctx->cameraUniformBuffers[i], NULL);
            }
        }
        free(ctx->cameraUniformBuffers);
        ctx->cameraUniformBuffers = NULL;
    }

    if (ctx->cameraUniformBuffersMemory) {
        for (u32 i = 0; i < ctx->maxFramesInFlight; i++) {
            if (ctx->cameraUniformBuffersMemory[i]) {
                vkFreeMemory(ctx->device, ctx->cameraUniformBuffersMemory[i], NULL);
            }
        }
        free(ctx->cameraUniformBuffersMemory);
        ctx->cameraUniformBuffersMemory = NULL;
    }

    if (ctx->cameraDescriptorSets) {
        free(ctx->cameraDescriptorSets);
        ctx->cameraDescriptorSets = NULL;
    }

    if (ctx->cameraDescriptorSetLayout) {
        vkDestroyDescriptorSetLayout(ctx->device, ctx->cameraDescriptorSetLayout, NULL);
        ctx->cameraDescriptorSetLayout = VK_NULL_HANDLE;
    }
}


void cleanup_vulkan(Geptil_VulkanContext* ctx) {
    vkDeviceWaitIdle(ctx->device);

    cleanup_sync_objects(ctx);
    destroy_swapchain(ctx);
    destroyCameraResources(ctx);

    if (ctx->graphicsPipeline) {
        vkDestroyPipeline(ctx->device, ctx->graphicsPipeline, NULL);
    }

    if (ctx->pipelineLayout) {
        vkDestroyPipelineLayout(ctx->device, ctx->pipelineLayout, NULL);
    }

    if (ctx->commandPool) {
        if (ctx->commandBuffers) {
            vkFreeCommandBuffers(ctx->device, ctx->commandPool, ctx->imageCount, ctx->commandBuffers);
            free(ctx->commandBuffers);
            ctx->commandBuffers = NULL;
        }
        vkDestroyCommandPool(ctx->device, ctx->commandPool, NULL);
        ctx->commandPool = VK_NULL_HANDLE;
    }

    if (ctx->renderPass) {
        vkDestroyRenderPass(ctx->device, ctx->renderPass, NULL);
    }

    if (ctx->device) {
        vkDestroyDevice(ctx->device, NULL);
    }

    if (ctx->surface) {
        vkDestroySurfaceKHR(ctx->instance, ctx->surface, NULL);
    }

    if (ctx->instance) {
        vkDestroyInstance(ctx->instance, NULL);
    }

    LOG_INFO("Vulkan resources cleaned up");
}
