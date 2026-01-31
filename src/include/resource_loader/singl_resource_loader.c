#include <stdio.h>
#include <stdlib.h>
#include "../vulkan/vulkan_utils.h"
#include "../vulkan/core/vulkan_vertex_buffer.h"
#include <string.h>
#include "singl_resource_loader.h"

#include <inttypes.h> // для PRIu32

void debugPrintSolidVertices(const void* data, size_t size) {
    size_t vertexCount = size / sizeof(VertexSolid);
    const VertexSolid* v = (const VertexSolid*)data;

    printf("VertexSolid debug dump:\n");
    printf("Total vertices: %zu\n", vertexCount);

    size_t dumpCount = 100;

    for (size_t i = 0; i < dumpCount; ++i) {
        printf(
            "[%zu] pos = (%f, %f, %f), color = 0x%08" PRIX32 "\n",
            i,
            v[i].pos[0],
            v[i].pos[1],
            v[i].pos[2],
            v[i].color
        );
    }
}

void* readBinaryFile(const char* path, size_t* outSize) {
    FILE* f = fopen(path, "rb");
    if (!f) return NULL;

    fseek(f, 0, SEEK_END);
    size_t size = ftell(f);
    rewind(f);

    void* data = malloc(size);
    fread(data, 1, size, f);
    fclose(f);

    *outSize = size;
    return data;
}

void loadSolidVertices(
    Geptil_VulkanContext* ctx,
    const char* path,
    VkBuffer dstBuffer
) {
    size_t dataSize;
    void* vertexData = readBinaryFile(path, &dataSize);
    if (!vertexData) {
        printf("Failed to read vertex file: %s\n", path);
        return;
    }

    VkBuffer stagingBuffer;
    VkDeviceMemory stagingMemory;

    createBuffer(
        ctx,
        dataSize,
        VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
        VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
        &stagingBuffer,
        &stagingMemory
    );

    // копируем данные CPU → staging
    void* mapped;
    vkMapMemory(ctx->device, stagingMemory, 0, dataSize, 0, &mapped);
    memcpy(mapped, vertexData, dataSize);
    vkUnmapMemory(ctx->device, stagingMemory);

    // staging → device local vertex buffer
    copyBuffer(ctx, stagingBuffer, dstBuffer, dataSize);

    vkDestroyBuffer(ctx->device, stagingBuffer, NULL);
    vkFreeMemory(ctx->device, stagingMemory, NULL);

    debugPrintSolidVertices(vertexData, dataSize);

    free(vertexData);

    printf("Loaded solid vertices: %zu bytes\n", dataSize);
}
