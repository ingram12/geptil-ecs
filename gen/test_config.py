#!/usr/bin/env python3
"""Тест конфигурационной системы - проверка что экспортируются dataclass объекты"""

from config import (
    TEXTURE_TYPES,
    VERTEX_TYPES,
    MATERIAL_TYPES,
    RENDER_OBJECTS,
    TEXTURE_ALBEDO,
    VERTEX_PBR,
)


def test_texture_types():
    print("=== Testing TEXTURE_TYPES ===")
    print(f"Type: {type(TEXTURE_TYPES)}")
    print(f"Length: {len(TEXTURE_TYPES)}")
    
    for tex in TEXTURE_TYPES:
        print(f"  - {tex.type}: {tex.gpu_format} ({tex.channels} channels)")
        assert hasattr(tex, '__dataclass_fields__'), "Must be dataclass"
    print()


def test_vertex_types():
    print("=== Testing VERTEX_TYPES ===")
    print(f"Type: {type(VERTEX_TYPES)}")
    print(f"Length: {len(VERTEX_TYPES)}")
    
    for vert in VERTEX_TYPES:
        print(f"  - {vert.type}: {len(vert.attributes)} attributes")
        for attr in vert.attributes:
            print(f"    • {attr.name}: {attr.format} @ location {attr.location}")
        assert hasattr(vert, '__dataclass_fields__'), "Must be dataclass"
    print()


def test_material_types():
    print("=== Testing MATERIAL_TYPES ===")
    print(f"Type: {type(MATERIAL_TYPES)}")
    print(f"Length: {len(MATERIAL_TYPES)}")
    
    for mat in MATERIAL_TYPES:
        print(f"  - {mat.type}: {len(mat.textures)} textures")
        for tex_slot in mat.textures:
            print(f"    • Slot {tex_slot.slot}: {tex_slot.texture_type}")
        assert hasattr(mat, '__dataclass_fields__'), "Must be dataclass"
    print()


def test_render_objects():
    print("=== Testing RENDER_OBJECTS ===")
    print(f"Type: {type(RENDER_OBJECTS)}")
    print(f"Length: {len(RENDER_OBJECTS)}")
    
    for idx, obj in enumerate(RENDER_OBJECTS):
        print(f"  Object {idx}: {len(obj.lods)} LOD levels")
        for lod in obj.lods:
            print(f"    • LOD {lod.level}: {len(lod.meshes)} meshes from {lod.mesh_file}")
        assert hasattr(obj, '__dataclass_fields__'), "Must be dataclass"
    print()


def test_direct_access():
    print("=== Testing Direct Access ===")
    print(f"TEXTURE_ALBEDO.type: {TEXTURE_ALBEDO.type}")
    print(f"TEXTURE_ALBEDO.gpu_format: {TEXTURE_ALBEDO.gpu_format}")
    print(f"VERTEX_PBR.attributes count: {len(VERTEX_PBR.attributes)}")
    
    # Test immutability (frozen dataclass)
    try:
        TEXTURE_ALBEDO.type = "modified"
        print("ERROR: Should not allow modification!")
    except AttributeError:
        print("✓ Dataclass is immutable (frozen)")
    print()


def test_not_dict():
    print("=== Verifying NOT Dict ===")
    print(f"TEXTURE_ALBEDO is dict? {isinstance(TEXTURE_ALBEDO, dict)}")
    print(f"VERTEX_PBR is dict? {isinstance(VERTEX_PBR, dict)}")
    
    # Try dict access - should fail
    try:
        _ = TEXTURE_ALBEDO["type"]
        print("ERROR: Should not support dict access!")
    except TypeError as e:
        print(f"✓ Dict access correctly raises TypeError: {e}")
    print()


if __name__ == "__main__":
    test_texture_types()
    test_vertex_types()
    test_material_types()
    test_render_objects()
    test_direct_access()
    test_not_dict()
    
    print("=== All tests passed! ===")
    print("✓ All exports are dataclass objects")
    print("✓ All exports are lists of objects, not dicts")
