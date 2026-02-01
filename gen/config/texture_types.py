# gen/config/texture_types.py
"""DSL для определения типов текстур"""

from dataclasses import dataclass
from typing import List, Literal


# Allowed texture sizes (power of 2)
TEXTURE_SIZE_128 = 128
TEXTURE_SIZE_256 = 256
TEXTURE_SIZE_512 = 512
TEXTURE_SIZE_1024 = 1024
TEXTURE_SIZE_2048 = 2048
TEXTURE_SIZE_4096 = 4096

ALLOWED_TEXTURE_SIZES = [
    TEXTURE_SIZE_128,
    TEXTURE_SIZE_256,
    TEXTURE_SIZE_512,
    TEXTURE_SIZE_1024,
    TEXTURE_SIZE_2048,
    TEXTURE_SIZE_4096,
]


TextureTypeName = Literal[
    "texture_albedo",
    "texture_normal",
    "texture_metallic",
    "texture_roughness",
    "texture_ambient_occlusion",
]
TextureCompression = Literal["BC7", "BC5", "BC4"]
TextureGpuFormat = Literal[
    "VK_FORMAT_BC7_SRGB_BLOCK",
    "VK_FORMAT_BC5_UNORM_BLOCK",
    "VK_FORMAT_BC4_UNORM_BLOCK",
]


@dataclass(frozen=True)
class TextureType:
    """Описание типа текстуры"""
    type: TextureTypeName
    color_space: Literal["sRGB", "linear"]
    channels: int
    alpha: bool
    compression: TextureCompression
    gpu_format: TextureGpuFormat
    allowed_sizes: List[int]

    def __post_init__(self):
        assert self.channels in [1, 2, 3, 4], f"Invalid channel count: {self.channels}"
        assert len(self.allowed_sizes) > 0, "Must have at least one allowed size"
        assert all(s > 0 and (s & (s - 1)) == 0 for s in self.allowed_sizes), \
            "All sizes must be power of 2"


# ============================================================
# Texture Type Definitions
# ============================================================

TEXTURE_ALBEDO = TextureType(
    type="texture_albedo",
    color_space="sRGB",
    channels=3,
    alpha=False,
    compression="BC7",
    gpu_format="VK_FORMAT_BC7_SRGB_BLOCK",
    allowed_sizes=[128, 512, 1024, 2048],
)

TEXTURE_NORMAL = TextureType(
    type="texture_normal",
    color_space="linear",
    channels=2,
    alpha=False,
    compression="BC5",
    gpu_format="VK_FORMAT_BC5_UNORM_BLOCK",
    allowed_sizes=[128, 512, 1024],
)

TEXTURE_METALLIC = TextureType(
    type="texture_metallic",
    color_space="linear",
    channels=1,
    alpha=False,
    compression="BC4",
    gpu_format="VK_FORMAT_BC4_UNORM_BLOCK",
    allowed_sizes=[128, 512],
)

TEXTURE_ROUGHNESS = TextureType(
    type="texture_roughness",
    color_space="linear",
    channels=1,
    alpha=False,
    compression="BC4",
    gpu_format="VK_FORMAT_BC4_UNORM_BLOCK",
    allowed_sizes=[128, 512],
)

TEXTURE_AMBIENT_OCCLUSION = TextureType(
    type="texture_ambient_occlusion",
    color_space="linear",
    channels=1,
    alpha=False,
    compression="BC4",
    gpu_format="VK_FORMAT_BC4_UNORM_BLOCK",
    allowed_sizes=[128, 512],
)

# Collection of all texture types
TEXTURE_TYPES = [
    TEXTURE_ALBEDO,
    TEXTURE_NORMAL,
    TEXTURE_METALLIC,
    TEXTURE_ROUGHNESS,
    TEXTURE_AMBIENT_OCCLUSION,
]


def get_texture_type(type_name: TextureTypeName) -> TextureType:
    """Получить тип текстуры по имени"""
    for tex_type in TEXTURE_TYPES:
        if tex_type.type == type_name:
            return tex_type
    raise ValueError(f"Unknown texture type: {type_name}")
