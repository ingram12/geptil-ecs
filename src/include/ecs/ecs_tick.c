#include "ecs_tick.h"
#include "../../systems/input.h"
#include "../../systems/camera.h"

void geptil_ecs_tick(Geptil_Context *ctx) {
    geptil_system_input(ctx);
    geptil_system_camera(ctx);
}
