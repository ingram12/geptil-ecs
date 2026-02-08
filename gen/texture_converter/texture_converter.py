"""
Texture converter: JPEG/PNG -> BC7/BC5/BC4 compressed formats
Returns raw BC-compressed bytes (no headers)
"""

import os
from typing import Dict, List

import numpy as np
from PIL import Image

from config.texture_types import TextureGpuFormat, TextureType


# BC compression format constants
BC7_BLOCK_SIZE = 16  # bytes per 4x4 block
BC5_BLOCK_SIZE = 16  # bytes per 4x4 block
BC4_BLOCK_SIZE = 8   # bytes per 4x4 block


def _get_bc_format(gpu_format: TextureGpuFormat) -> str:
    gpu_to_bc = {
        "VK_FORMAT_BC4_UNORM_BLOCK": "BC4",
        "VK_FORMAT_BC5_UNORM_BLOCK": "BC5",
        "VK_FORMAT_BC7_SRGB_BLOCK": "BC7",
    }

    if gpu_format not in gpu_to_bc:
        raise ValueError(f"Invalid GPU format: {gpu_format}")

    return gpu_to_bc[gpu_format]


def _prepare_image_for_format(img: Image.Image, bc_format: str) -> Image.Image:
    if bc_format == "BC4":
        return img.convert("L")
    if bc_format == "BC5":
        return img.convert("RGB")
    return img.convert("RGBA")


def _encode_bc7_block(block: np.ndarray) -> bytes:
    """Encode single BC7 block (16 bytes)"""
    avg_color = np.mean(block, axis=(0, 1)).astype(np.uint8)

    block_data = bytearray(16)
    block_data[0] = 0x40
    block_data[1] = avg_color[2]
    block_data[2] = avg_color[1]
    block_data[3] = avg_color[0]
    if block.shape[2] > 3:
        block_data[4] = avg_color[3]

    return bytes(block_data)


def _encode_bc4_block(block: np.ndarray) -> bytes:
    """Encode single BC4 block (8 bytes)"""
    if len(block.shape) > 2:
        block = block[:, :, 0]

    block_data = bytearray(8)
    min_val = np.min(block)
    max_val = np.max(block)

    block_data[0] = int(max_val)
    block_data[1] = int(min_val)
    block_data[2:8] = bytes([0xFF] * 6)

    return bytes(block_data)


def _encode_bc5_block(block: np.ndarray) -> bytes:
    """Encode single BC5 block (16 bytes) - two BC4 blocks for RG"""
    r_block = block[:, :, 0]
    g_block = block[:, :, 1] if block.shape[2] > 1 else block[:, :, 0]

    bc4_r = _encode_bc4_block(r_block)
    bc4_g = _encode_bc4_block(g_block)

    return bc4_r + bc4_g


def _compress_bc7(img_array: np.ndarray) -> bytes:
    height, width = img_array.shape[:2]
    block_width = (width + 3) // 4
    block_height = (height + 3) // 4

    compressed_data = bytearray()

    for by in range(block_height):
        for bx in range(block_width):
            y_start = by * 4
            x_start = bx * 4
            y_end = min(y_start + 4, height)
            x_end = min(x_start + 4, width)

            block = img_array[y_start:y_end, x_start:x_end]

            if block.shape[0] < 4 or block.shape[1] < 4:
                padded = np.zeros((4, 4, img_array.shape[2]), dtype=np.uint8)
                padded[:block.shape[0], :block.shape[1]] = block
                block = padded

            compressed_data.extend(_encode_bc7_block(block))

    return bytes(compressed_data)


def _compress_bc5(img_array: np.ndarray) -> bytes:
    if img_array.shape[2] < 2:
        raise ValueError("BC5 requires at least 2 channels (RG for normal maps)")

    height, width = img_array.shape[:2]
    block_width = (width + 3) // 4
    block_height = (height + 3) // 4

    compressed_data = bytearray()

    for by in range(block_height):
        for bx in range(block_width):
            y_start = by * 4
            x_start = bx * 4
            y_end = min(y_start + 4, height)
            x_end = min(x_start + 4, width)

            block = img_array[y_start:y_end, x_start:x_end]

            if block.shape[0] < 4 or block.shape[1] < 4:
                padded = np.zeros((4, 4, img_array.shape[2]), dtype=np.uint8)
                padded[:block.shape[0], :block.shape[1]] = block
                block = padded

            compressed_data.extend(_encode_bc5_block(block))

    return bytes(compressed_data)


def _compress_bc4(img_array: np.ndarray) -> bytes:
    if len(img_array.shape) == 3:
        img_array = np.mean(img_array[:, :, :3], axis=2).astype(np.uint8)

    height, width = img_array.shape[:2]
    block_width = (width + 3) // 4
    block_height = (height + 3) // 4

    compressed_data = bytearray()

    for by in range(block_height):
        for bx in range(block_width):
            y_start = by * 4
            x_start = bx * 4
            y_end = min(y_start + 4, height)
            x_end = min(x_start + 4, width)

            block = img_array[y_start:y_end, x_start:x_end]

            if block.shape[0] < 4 or block.shape[1] < 4:
                padded = np.zeros((4, 4), dtype=np.uint8)
                padded[:block.shape[0], :block.shape[1]] = block
                block = padded

            compressed_data.extend(_encode_bc4_block(block))

    return bytes(compressed_data)


def _compress_image(img: Image.Image, bc_format: str) -> bytes:
    img_array = np.array(img, dtype=np.uint8)

    if bc_format == "BC7":
        return _compress_bc7(img_array)
    if bc_format == "BC5":
        return _compress_bc5(img_array)
    if bc_format == "BC4":
        return _compress_bc4(img_array)

    raise ValueError(f"Unknown BC format: {bc_format}")


def _build_mip_chain(img: Image.Image, bc_format: str) -> List[bytes]:
    mip_levels: List[bytes] = []
    current = img
    width, height = current.size

    while True:
        prepared = _prepare_image_for_format(current, bc_format)
        mip_levels.append(_compress_image(prepared, bc_format))

        if width == 1 and height == 1:
            break

        width = max(1, width // 2)
        height = max(1, height // 2)
        current = current.resize((width, height), Image.LANCZOS)

    return mip_levels


def convert_texture(
    input_path: str,
    texture_type: TextureType
) -> Dict[int, bytes]:
    """
    Convert JPEG/PNG image to BC compressed formats with mip chains for each allowed size.

    Args:
        input_path: Path to input JPEG/PNG image (must be square)
        texture_type: Target texture type (contains gpu_format and allowed_sizes)

    Returns:
        Dictionary mapping size -> raw BC-compressed bytes for all mip levels (concatenated)

    Raises:
        ValueError: If input file doesn't exist, image not square, or format is invalid
        IOError: If conversion fails
    """
    if not os.path.exists(input_path):
        raise ValueError(f"Input file not found: {input_path}")

    bc_format = _get_bc_format(texture_type.gpu_format)

    base_img = Image.open(input_path)
    if base_img.mode not in ["RGB", "RGBA", "L"]:
        base_img = base_img.convert("RGB")

    if base_img.size[0] != base_img.size[1]:
        raise ValueError("Input image must be square")

    results: Dict[int, bytes] = {}

    for size in sorted(texture_type.allowed_sizes, reverse=True):
        resized = base_img.resize((size, size), Image.LANCZOS)
        mip_levels = _build_mip_chain(resized, bc_format)
        results[size] = b"".join(mip_levels)

    return results
