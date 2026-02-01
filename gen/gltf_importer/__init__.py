"""gltf_importer package

Provides simple functions to extract vertex/index buffers from a .glb file
and save binary arrays compatible with the original script.
"""
from .parser import load_glb, parse_geometry, save_binary_data, parse_and_save

__all__ = ["load_glb", "parse_geometry", "save_binary_data", "parse_and_save"]
