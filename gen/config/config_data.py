# gen/config/config_data.py
"""Единый объект конфигурации для удобного доступа ко всем данным"""

from dataclasses import dataclass
from typing import List, Dict

from .texture_types import TextureType, TEXTURE_TYPES
from .vertex_types import VertexType, VERTEX_TYPES
from .material_types import MaterialType, MATERIAL_TYPES
from .render_objects import RenderObject, RENDER_OBJECTS, MESH_ATTRIBUTE_MAPPING


@dataclass(frozen=True)
class ConfigData:
    """Сводный объект конфигурации"""
    texture_types: List[TextureType]
    vertex_types: List[VertexType]
    material_types: List[MaterialType]
    render_objects: List[RenderObject]
    mesh_attribute_mapping: Dict[str, str]


CONFIG_DATA = ConfigData(
    texture_types=TEXTURE_TYPES,
    vertex_types=VERTEX_TYPES,
    material_types=MATERIAL_TYPES,
    render_objects=RENDER_OBJECTS,
    mesh_attribute_mapping=MESH_ATTRIBUTE_MAPPING,
)


def get_config_data() -> ConfigData:
    """Получить единый объект конфигурации"""
    return CONFIG_DATA
