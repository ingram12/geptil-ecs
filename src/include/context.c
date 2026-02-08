#include "context.h"
#include "logger/logger.h"
#include "vulkan/vulkan_init.h"
#include <GLFW/glfw3.h>
#include "time/time.h"

void geptil_init_context(Geptil_Context *context)
{
    if (!context) {
        LOG_FATAL("Context pointer is NULL");
    };

    geptil_arena_init(&context->arena, 1024 * 1024 * 10); // 10 MB
    geptil_init_ecs(&context->arena, &context->ecs);
    geptil_time_init(&context->time, 1.0 / 60.0);

    init_vulkan(&context->vulkan, "geptil", "geptil engine", 800, 600);
}

void geptil_destroy_context(Geptil_Context *context)
{
    if (!context)
        return;
    geptil_arena_destroy(&context->arena);
}
