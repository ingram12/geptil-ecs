#include <stdio.h>
#include "resource_loader.h"
#include "../logger/logger.h"
#include "../context.h"

int resource_worker_func(void* arg) {
    Geptil_Context* ctx = (Geptil_Context*)arg;
    Geptil_ResourceLoader* loader = &ctx->resource_loader;

    while (!atomic_load(&loader->shutdown)) {
        uint32_t tex_id = 0;

        // --- КРИТИЧЕСКАЯ СЕКЦИЯ ---
        mtx_lock(&loader->mutex);
        while (loader->queue_count == 0 && !atomic_load(&loader->shutdown)) {
            cnd_wait(&loader->cond_var, &loader->mutex);
        }

        if (atomic_load(&loader->shutdown)) {
            mtx_unlock(&loader->mutex);
            break;
        }

        // Забираем ID текстуры из очереди
        tex_id = loader->task_queue[loader->head];
        loader->head = (loader->head + 1) % 256;
        loader->queue_count--;
        mtx_unlock(&loader->mutex);
        // --------------------------

        // Твоя пассивная магия:
        // 1. Ставим статус TEX_STATE_LOADING
        // 2. Читаем файл последовательно
        // 3. Копируем в GPU
        // 4. Ставим статус TEX_STATE_READY
        
        LOG_INFO("Loader: Processing texture %u\n", tex_id);
    }

    return 0;
}

bool resource_loader_init(Geptil_Context* ctx) {
    Geptil_ResourceLoader* loader = &ctx->resource_loader;

    loader->shutdown = false;
    loader->queue_count = 0;
    loader->head = 0;
    loader->tail = 0;

    if (mtx_init(&loader->mutex, mtx_plain) != thrd_success) return false;
    if (cnd_init(&loader->cond_var) != thrd_success) return false;

    if (thrd_create(&loader->thread, resource_worker_func, ctx) != thrd_success) {
        return false;
    }

    return true;
}

bool resource_loader_push(Geptil_ResourceLoader* loader, uint32_t tex_id) {
    mtx_lock(&loader->mutex);

    // Если очередь переполнена, просто выходим.
    // Твоя LOD-система в основном потоке всё равно попросит эту текстуру в следующем кадре.
    if (loader->queue_count >= 256) {
        mtx_unlock(&loader->mutex);
        return false;
    }

    loader->task_queue[loader->tail] = tex_id;
    loader->tail = (loader->tail + 1) % 256;
    loader->queue_count++;

    // Сигнализируем загрузчику, что появилась работа
    cnd_signal(&loader->cond_var);

    mtx_unlock(&loader->mutex);
    return true;
}

void resource_loader_shutdown(Geptil_ResourceLoader* loader) {
    // 1. Устанавливаем флаг завершения
    atomic_store(&loader->shutdown, true);

    // 2. Будим поток, если он спал в ожидании задач
    // Без этого сигнала поток останется висеть на cnd_wait бесконечно
    mtx_lock(&loader->mutex);
    cnd_signal(&loader->cond_var);
    mtx_unlock(&loader->mutex);

    // 3. Ждем, пока поток официально завершит выполнение своей функции
    int res;
    thrd_join(loader->thread, &res);

    // 4. Очищаем ресурсы синхронизации
    mtx_destroy(&loader->mutex);
    cnd_destroy(&loader->cond_var);
    
    LOG_INFO("Loader: Shutdown complete.\n");
}
