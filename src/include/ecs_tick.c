#include "ecs_tick.h"
#include "../systems/input.h"
#include "../systems/camera.h"
#include "logger/logger.h"

void geptil_ecs_tick(Geptil_Context *ctx) {
    geptil_system_input(ctx);
    geptil_system_camera(ctx);

    LOG_INFO("ECS Tick complete");
}
