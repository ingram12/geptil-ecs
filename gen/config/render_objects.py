# gen/config/render_objects.py
"""DSL для определения рендер объектов"""

from dataclasses import dataclass
from typing import List, Dict, Optional, Literal


TextureTypeName = Literal[
    "texture_albedo",
    "texture_normal",
    "texture_metallic",
    "texture_roughness",
    "texture_ambient_occlusion",
]
MaterialTypeName = Literal[
    "material_solid_vertex",
    "material_textured",
    "material_pbr_opaque",
]


@dataclass(frozen=True)
class MeshConfig:
    """Конфигурация меша в LOD"""
    mesh_name: str
    material_type: MaterialTypeName
    textures: Dict[TextureTypeName, str]  # texture_type -> file_path

    def __post_init__(self):
        assert len(self.mesh_name) > 0, "Mesh name cannot be empty"


@dataclass(frozen=True)
class LODLevel:
    """Уровень детализации (Level of Detail)"""
    level: int
    mesh_file: str
    meshes: List[MeshConfig]

    def __post_init__(self):
        assert self.level >= 0, f"LOD level must be non-negative: {self.level}"
        assert len(self.mesh_file) > 0, "Mesh file path cannot be empty"
        assert len(self.meshes) > 0, "Must have at least one mesh"


@dataclass(frozen=True)
class RenderObject:
    """Описание рендер объекта с LOD уровнями"""
    lods: List[LODLevel]

    def __post_init__(self):
        assert len(self.lods) > 0, "Must have at least one LOD level"
        levels = [lod.level for lod in self.lods]
        assert sorted(levels) == levels, "LOD levels must be in ascending order"


# ============================================================
# Mesh Attribute Mapping
# ============================================================

MESH_ATTRIBUTE_MAPPING = {
    "position": "POSITION",
    "normal": "NORMAL",
    "uv": "TEXCOORD_0",
    "tangent": "TANGENT",
    "color": "COLOR_0",
}


# ============================================================
# Render Object Definitions
# ============================================================

RENDER_OBJECT_EXAMPLE = RenderObject(
    lods=[
        LODLevel(
            level=0,
            mesh_file="res/meshes/mesh.glb",
            meshes=[
                MeshConfig(
                    mesh_name="Cube",
                    material_type="material_textured",
                    textures={
                        "texture_albedo": "res/textures/albedo.png",
                    },
                ),
            ],
        ),
        LODLevel(
            level=1,
            mesh_file="res/meshes/mesh.glb",
            meshes=[
                MeshConfig(
                    mesh_name="Cube",
                    material_type="material_solid_vertex",
                    textures={},
                ),
            ],
        ),
    ],
)

# Collection of all render objects
RENDER_OBJECTS = [
    RENDER_OBJECT_EXAMPLE,
]
