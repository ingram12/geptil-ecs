#pragma once

#include "memory/arena.h"
#include "ecs/ecs.h"
#include "vulkan/vulkan_context.h"
#include "render/render_resources.h"
#include "resource_loader/resource_loader.h"
#include <stdbool.h>
#include "time/time.h"

typedef struct Geptil_WorldRefs {
    Geptil_EntityId main_camera;
    Geptil_EntityId input_state;
} Geptil_WorldRefs;

typedef struct Geptil_Context {
    Geptil_Ecs ecs;
    Geptil_WorldRefs refs;
    Geptil_Arena arena;
    Geptil_VulkanContext vulkan;
    Geptil_Time time;
    Geptil_RenderResources render_resources;
    Geptil_ResourceLoader resource_loader;
} Geptil_Context;

void geptil_init_context(Geptil_Context *context);
void geptil_destroy_context(Geptil_Context* context);

bool resource_loader_init(Geptil_Context* ctx);
