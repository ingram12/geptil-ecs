# gen/config/__init__.py
"""DSL для конфигурации генератора ресурсов"""

from .texture_types import (
    TextureType,
    TEXTURE_TYPES,
    TEXTURE_ALBEDO,
    TEXTURE_NORMAL,
    TEXTURE_METALLIC,
    TEXTURE_ROUGHNESS,
    TEXTURE_AMBIENT_OCCLUSION,
    get_texture_type,
)

from .vertex_types import (
    VertexAttribute,
    VertexType,
    VERTEX_TYPES,
    VERTEX_SOLID_COLOR,
    VERTEX_TEXTURED,
    VERTEX_PBR,
    get_vertex_type,
)

from .material_types import (
    TextureSlot,
    MaterialType,
    MATERIAL_TYPES,
    MATERIAL_SOLID_VERTEX,
    MATERIAL_TEXTURED,
    MATERIAL_PBR_OPAQUE,
    get_material_type,
)

from .render_objects import (
    MeshConfig,
    LODLevel,
    RenderObject,
    MESH_ATTRIBUTE_MAPPING,
    RENDER_OBJECTS,
    RENDER_OBJECT_EXAMPLE,
)

from .config_data import (
    ConfigData,
    CONFIG_DATA,
    get_config_data,
)

__all__ = [
    # Texture Types
    "TextureType",
    "TEXTURE_TYPES",
    "TEXTURE_ALBEDO",
    "TEXTURE_NORMAL",
    "TEXTURE_METALLIC",
    "TEXTURE_ROUGHNESS",
    "TEXTURE_AMBIENT_OCCLUSION",
    "get_texture_type",
    
    # Vertex Types
    "VertexAttribute",
    "VertexType",
    "VERTEX_TYPES",
    "VERTEX_SOLID_COLOR",
    "VERTEX_TEXTURED",
    "VERTEX_PBR",
    "get_vertex_type",
    
    # Material Types
    "TextureSlot",
    "MaterialType",
    "MATERIAL_TYPES",
    "MATERIAL_SOLID_VERTEX",
    "MATERIAL_TEXTURED",
    "MATERIAL_PBR_OPAQUE",
    "get_material_type",
    
    # Render Objects
    "MeshConfig",
    "LODLevel",
    "RenderObject",
    "MESH_ATTRIBUTE_MAPPING",
    "RENDER_OBJECTS",
    "RENDER_OBJECT_EXAMPLE",

    # Config Data
    "ConfigData",
    "CONFIG_DATA",
    "get_config_data",
]
