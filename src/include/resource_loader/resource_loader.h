#pragma once

#include "../../../external/tinycthread/source/tinycthread.h"
#include "../core_types.h"
#include <stdatomic.h>
#include <stdbool.h>

typedef struct {
    thrd_t thread;            // Дескриптор потока
    mtx_t mutex;              // Для защиты очереди задач
    cnd_t cond_var;           // Для сна/пробуждения потока
    _Atomic bool shutdown;    // Флаг для корректного завершения
    
    // Очередь (упрощенно)
    u32 task_queue[256]; 
    u32 queue_count;
    u32 head;
    u32 tail;
} ResourceLoader;

bool resource_loader_init(ResourceLoader* loader);
