#pragma once

#include "../core_types.h"
#include <vulkan/vulkan.h>

typedef enum TextureType {
    TEXTURE_ALBEDO_128 = 0,
    TEXTURE_ALBEDO_512,
    TEXTURE_ALBEDO_1024,
    TEXTURE_ALBEDO_2048,
    TEXTURE_NORMAL_128,
    TEXTURE_NORMAL_512,
    TEXTURE_NORMAL_1024,
    TEXTURE_METALLIC_128,
    TEXTURE_METALLIC_512,
    TEXTURE_ROUGHNESS_128,
    TEXTURE_ROUGHNESS_512,
    TEXTURE_AMBIENT_OCCLUSION_128,
    TEXTURE_AMBIENT_OCCLUSION_512,
    TEXTURE_COUNT
} TextureType;

typedef struct TextureTypeInfo {
    TextureType type;
    VkFormat vk_format;          // формат пикселей / блок сжатия
    VkColorSpaceKHR color_space; // sRGB или linear (для swapchain или текстур)
    u16 channels;                // количество каналов, можно для логики
    bool has_alpha;              // нужен ли alpha
    u32 size;                    // размер текстуры (ширина и высота в пикселях, квадратная)
} TextureTypeInfo;

static const TextureTypeInfo texture_type_infos[TEXTURE_COUNT] = {
    { TEXTURE_ALBEDO_128,        VK_FORMAT_BC7_SRGB_BLOCK,    VK_COLOR_SPACE_SRGB_NONLINEAR_KHR, 3,  false,  128 },
    { TEXTURE_ALBEDO_512,        VK_FORMAT_BC7_SRGB_BLOCK,    VK_COLOR_SPACE_SRGB_NONLINEAR_KHR, 3,  false,  512 },
    { TEXTURE_ALBEDO_1024,       VK_FORMAT_BC7_SRGB_BLOCK,    VK_COLOR_SPACE_SRGB_NONLINEAR_KHR, 3,  false,  1024 },
    { TEXTURE_ALBEDO_2048,       VK_FORMAT_BC7_SRGB_BLOCK,    VK_COLOR_SPACE_SRGB_NONLINEAR_KHR, 3,  false,  2048 },
    { TEXTURE_NORMAL_128,        VK_FORMAT_BC5_UNORM_BLOCK,   VK_COLOR_SPACE_SRGB_NONLINEAR_KHR, 2,  false, 128 },
    { TEXTURE_NORMAL_512,        VK_FORMAT_BC5_UNORM_BLOCK,   VK_COLOR_SPACE_SRGB_NONLINEAR_KHR, 2,  false, 512 },
    { TEXTURE_NORMAL_1024,       VK_FORMAT_BC5_UNORM_BLOCK,   VK_COLOR_SPACE_SRGB_NONLINEAR_KHR, 2,  false, 1024 },
    { TEXTURE_METALLIC_128,      VK_FORMAT_BC4_UNORM_BLOCK,          VK_COLOR_SPACE_SRGB_NONLINEAR_KHR, 1,  false, 128 },
    { TEXTURE_METALLIC_512,      VK_FORMAT_BC4_UNORM_BLOCK,          VK_COLOR_SPACE_SRGB_NONLINEAR_KHR, 1,  false, 512 },
    { TEXTURE_ROUGHNESS_128,     VK_FORMAT_BC4_UNORM_BLOCK,          VK_COLOR_SPACE_SRGB_NONLINEAR_KHR, 1,  false, 128 },
    { TEXTURE_ROUGHNESS_512,     VK_FORMAT_BC4_UNORM_BLOCK,          VK_COLOR_SPACE_SRGB_NONLINEAR_KHR, 1,  false, 512 },
    { TEXTURE_AMBIENT_OCCLUSION_128, VK_FORMAT_BC4_UNORM_BLOCK,          VK_COLOR_SPACE_SRGB_NONLINEAR_KHR, 1,  false, 128 },
    { TEXTURE_AMBIENT_OCCLUSION_512, VK_FORMAT_BC4_UNORM_BLOCK,      VK_COLOR_SPACE_SRGB_NONLINEAR_KHR, 1,  false, 512 }
};

typedef enum TextureLoadStatus {
    TEXTURE_NOT_LOADED = 0,
    TEXTURE_LOADING,
    TEXTURE_LOADED
} TextureLoadStatus;

typedef struct Texture {
    const char* file_resource_name;   // путь к файлу
    TextureType type;                 // тип текстуры
    u16 width;                        // ширина в пикселях (всегда степень 2, и квадратная равна высоте)
    u32 gpu_index;                    // индекс в массиве GPU текстур (для bind)
    _Atomic TextureLoadStatus status; // загружена ли в GPU
    _Atomic u64 last_frame_used;      // кадр, в котором текстура в последний раз использовалась
} Texture;

typedef enum MaterialPipelineType {
    PIPELINE_SOLID_COLOR_VERTEX = 0,
    PIPELINE_PBR_OPAQUE,
    PIPELINE_COUNT
} MaterialPipelineType;

typedef struct MaterialResources {
    // Ссылки на текстуры через индекс в массиве GPU текстур
    u32 albedo_texture_index;
    u32 normal_texture_index;
    u32 metallic_texture_index;
    u32 roughness_texture_index;
    u32 ao_texture_index;
} MaterialResources;

typedef enum MeshLoadStatus {
    MESH_NOT_LOADED = 0,
    MESH_LOADING,
    MESH_LOADED
} MeshLoadStatus;

typedef enum VertexType {
    VERTEX_SOLID_CONSTANT = 0,  // пока можем убрать, если отбрасываем Constant Solid Color
    VERTEX_SOLID_VERTEX,        // vertex color (у каждого вертекса свой цвет)
    VERTEX_TEXTURED,            // обычный текстурный
    VERTEX_PBR,                 // PBR: pos+normal+tangent+uv
    VERTEX_TYPE_COUNT
} VertexType;

typedef struct Mesh {
    const char* resource_name; // путь/имя файла
    VertexType vertex_type;           // какой vertex layout
    MaterialPipelineType pipeline_type; // какой pipeline использовать
    u32 material_resources_index;        // индекс в массиве MaterialResources
    u32 first_vertex;
    u32 vertex_count;
    u32 first_index;
    u32 index_count;
    _Atomic MeshLoadStatus status;     // загружен ли в GPU
    _Atomic u64 last_frame_used;       // кадр, в котором меш в последний раз использовалася
} Mesh;

// Один LOD уровня
typedef struct Lod {
    u32 level;                // LOD уровень (0 = высокий, 1 = средний, ...)
    u32 mesh_count;           // сколько мешей в этом LOD
    Mesh* meshes;             // массив мешей
} Lod;

// RenderObject — коллекция LOD
typedef struct RenderObject {
    u32 id;               // уникальный идентификатор RenderObject
    u32 lod_count;            // количество LOD
    u32* lod_indexes;         // массив индексов LOD
} RenderObject;

// Основные ресурсы рендера (текстуры, материалы, меши, LODы, RenderObjectы)
typedef struct RenderResources {
    // Массив текстур
    Texture* textures;
    u32 texture_count;

    // Массив материалов
    MaterialResources* materials;
    u32 material_count;

    // Массив мешей
    Mesh* meshes;
    u32 mesh_count;

    // Массив LOD (можно прямой массив LOD или массив указателей)
    Lod* lods;
    u32 lod_count;

    // Массив RenderObjects
    RenderObject* render_objects;
    u32 render_object_count;
} Geptil_RenderResources;
