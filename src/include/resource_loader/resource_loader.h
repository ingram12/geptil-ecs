#pragma once

#include "../../../external/tinycthread/source/tinycthread.h"
#include "../core_types.h"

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
} Geptil_ResourceLoader;
