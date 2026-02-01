# gen/config/material_types.py
"""DSL для определения типов материалов"""

from dataclasses import dataclass
from typing import List, Dict, Literal


TextureTypeName = Literal[
    "texture_albedo",
    "texture_normal",
    "texture_metallic",
    "texture_roughness",
    "texture_ambient_occlusion",
]
VertexTypeName = Literal["vertex_solid_color", "vertex_textured", "vertex_pbr"]
MaterialTypeName = Literal[
    "material_solid_vertex",
    "material_textured",
    "material_pbr_opaque",
]
PipelineName = Literal[
    "pipeline_solid_vertex",
    "pipeline_textured",
    "pipeline_pbr_opaque",
]


@dataclass(frozen=True)
class TextureSlot:
    """Слот текстуры в материале"""
    slot: int
    texture_type: TextureTypeName

    def __post_init__(self):
        assert self.slot >= 0, f"Slot must be non-negative: {self.slot}"


@dataclass(frozen=True)
class MaterialType:
    """Описание типа материала"""
    type: MaterialTypeName
    vertex_type: VertexTypeName
    pipeline: PipelineName
    textures: List[TextureSlot]
    push_constants: List[str]
    opaque: bool

    def __post_init__(self):
        slots = [tex.slot for tex in self.textures]
        assert len(slots) == len(set(slots)), "Duplicate texture slots"


# ============================================================
# Material Type Definitions
# ============================================================

MATERIAL_SOLID_VERTEX = MaterialType(
    type="material_solid_vertex",
    vertex_type="vertex_solid_color",
    pipeline="pipeline_solid_vertex",
    textures=[],
    push_constants=[],
    opaque=True,
)

MATERIAL_TEXTURED = MaterialType(
    type="material_textured",
    vertex_type="vertex_textured",
    pipeline="pipeline_textured",
    textures=[
        TextureSlot(slot=0, texture_type="texture_albedo"),
    ],
    push_constants=[],
    opaque=True,
)

MATERIAL_PBR_OPAQUE = MaterialType(
    type="material_pbr_opaque",
    vertex_type="vertex_pbr",
    pipeline="pipeline_pbr_opaque",
    textures=[
        TextureSlot(slot=0, texture_type="texture_albedo"),
        TextureSlot(slot=1, texture_type="texture_normal"),
        TextureSlot(slot=2, texture_type="texture_metallic"),
        TextureSlot(slot=3, texture_type="texture_roughness"),
        TextureSlot(slot=4, texture_type="texture_ambient_occlusion"),
    ],
    push_constants=[],
    opaque=True,
)

# Collection of all material types
MATERIAL_TYPES = [
    MATERIAL_SOLID_VERTEX,
    MATERIAL_TEXTURED,
    MATERIAL_PBR_OPAQUE,
]


def get_material_type(type_name: MaterialTypeName) -> MaterialType:
    """Получить тип материала по имени"""
    for mat_type in MATERIAL_TYPES:
        if mat_type.type == type_name:
            return mat_type
    raise ValueError(f"Unknown material type: {type_name}")
