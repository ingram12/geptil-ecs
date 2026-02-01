# gen/config/vertex_types.py
"""DSL для определения типов вершин"""

from dataclasses import dataclass
from typing import List, Literal


VertexAttributeName = Literal["position", "normal", "uv", "tangent", "color"]
VertexTypeName = Literal["vertex_solid_color", "vertex_textured", "vertex_pbr"]


@dataclass(frozen=True)
class VertexAttribute:
    """Описание атрибута вершины"""
    name: VertexAttributeName
    format: Literal["Vec2", "Vec3", "Vec4"]
    location: int

    def __post_init__(self):
        assert self.location >= 0, f"Location must be non-negative: {self.location}"


@dataclass(frozen=True)
class VertexType:
    """Описание типа вершины"""
    type: VertexTypeName
    indices_format: Literal["uint16", "uint32"]
    attributes: List[VertexAttribute]

    def __post_init__(self):
        assert len(self.attributes) > 0, "Must have at least one attribute"
        locations = [attr.location for attr in self.attributes]
        assert len(locations) == len(set(locations)), \
            f"Duplicate attribute locations in {self.type}: {locations}. Each location must be unique."


# ============================================================
# Vertex Type Definitions
# ============================================================

VERTEX_SOLID_COLOR = VertexType(
    type="vertex_solid_color",
    indices_format="uint16",
    attributes=[
        VertexAttribute(name="position", format="Vec3", location=0),
        VertexAttribute(name="normal", format="Vec3", location=1),
        VertexAttribute(name="color", format="Vec3", location=2),
    ],
)

VERTEX_TEXTURED = VertexType(
    type="vertex_textured",
    indices_format="uint16",
    attributes=[
        VertexAttribute(name="position", format="Vec3", location=0),
        VertexAttribute(name="normal", format="Vec3", location=1),
        VertexAttribute(name="uv", format="Vec2", location=2),
    ],
)

VERTEX_PBR = VertexType(
    type="vertex_pbr",
    indices_format="uint16",
    attributes=[
        VertexAttribute(name="position", format="Vec3", location=0),
        VertexAttribute(name="normal", format="Vec3", location=1),
        VertexAttribute(name="uv", format="Vec2", location=2),
        VertexAttribute(name="tangent", format="Vec4", location=3),
    ],
)

# Collection of all vertex types
VERTEX_TYPES = [
    VERTEX_SOLID_COLOR,
    VERTEX_TEXTURED,
    VERTEX_PBR,
]


def get_vertex_type(type_name: VertexTypeName) -> VertexType:
    """Получить тип вершины по имени"""
    for vert_type in VERTEX_TYPES:
        if vert_type.type == type_name:
            return vert_type
    raise ValueError(f"Unknown vertex type: {type_name}")
