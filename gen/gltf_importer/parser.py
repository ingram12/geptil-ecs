import os
import numpy as np
from pygltflib import GLTF2


def get_accessor_data(gltf: GLTF2, blob: bytes, accessor_idx):
    """Extract array data from binary blob by accessor index."""
    if accessor_idx is None:
        return None

    accessor = gltf.accessors[accessor_idx]
    if accessor.bufferView is None:
        return None

    buffer_view = gltf.bufferViews[accessor.bufferView]

    num_map = {"SCALAR": 1, "VEC2": 2, "VEC3": 3, "VEC4": 4}
    num_components = num_map[accessor.type]

    if accessor.componentType == 5126:
        dtype = np.float32
    elif accessor.componentType == 5123:
        dtype = np.uint16
    elif accessor.componentType == 5125:
        dtype = np.uint32
    else:
        return None

    start = (buffer_view.byteOffset or 0) + (accessor.byteOffset or 0)
    byte_size = accessor.count * num_components * np.dtype(dtype).itemsize

    raw_bytes = blob[start : start + byte_size]
    data = np.frombuffer(raw_bytes, dtype=dtype)
    return data.reshape((accessor.count, num_components))


def parse_geometry(gltf: GLTF2, blob: bytes, mesh_name: str = None):
    """Parse mesh (by name if given) and return dict with attribute arrays."""
    selected_mesh = None

    if mesh_name:
        for m in gltf.meshes:
            if m.name == mesh_name:
                selected_mesh = m
                break

    if not selected_mesh:
        if not gltf.meshes:
            raise ValueError("No meshes in glTF file")
        selected_mesh = gltf.meshes[0]

    primitive = selected_mesh.primitives[0]

    data = {
        "pos":     get_accessor_data(gltf, blob, primitive.attributes.POSITION),
        "norm":    get_accessor_data(gltf, blob, primitive.attributes.NORMAL),
        "uv":      get_accessor_data(gltf, blob, primitive.attributes.TEXCOORD_0),
        "tangent": get_accessor_data(gltf, blob, primitive.attributes.TANGENT),
        "color":   get_accessor_data(gltf, blob, primitive.attributes.COLOR_0),
        "indices": None,
        "index_count": 0,
    }

    if primitive.indices is not None:
        data["indices"] = get_accessor_data(gltf, blob, primitive.indices)
        data["index_count"] = gltf.accessors[primitive.indices].count

    return data


def save_binary_data(geo_data: dict, out_dir: str = '.'):
    """Save binary vertex/index files from geometry dict.

    Files produced (in `out_dir`):
    - vertices_solid.bin
    - vertices_textured.bin
    - vertices_pbr.bin
    - indices.bin (if available)
    """
    os.makedirs(out_dir, exist_ok=True)

    pos = geo_data["pos"]
    if pos is None:
        raise ValueError("Position attribute missing")
    count = len(pos)

    norm = geo_data["norm"] if geo_data["norm"] is not None else np.zeros((count, 3), dtype=np.float32)
    uv = geo_data["uv"] if geo_data["uv"] is not None else np.zeros((count, 2), dtype=np.float32)
    tangent = geo_data["tangent"] if geo_data["tangent"] is not None else np.zeros((count, 4), dtype=np.float32)
    color = geo_data["color"]

    # SOLID
    if color is None:
        color_u32 = np.full((count, 1), 0xFFFFFFFF, dtype=np.uint32)
    else:
        c = np.clip(color, 0.0, 1.0) * 255.0
        c = c.astype(np.uint8)
        color_u32 = (
            (c[:,0].astype(np.uint32) << 0)  |
            (c[:,1].astype(np.uint32) << 8)  |
            (c[:,2].astype(np.uint32) << 16) |
            (c[:,3].astype(np.uint32) << 24)
        ).reshape(count, 1)

    solid_dtype = np.dtype([
        ("pos",   np.float32, (3,)),
        ("color", np.uint32),
    ])

    solid = np.zeros(count, dtype=solid_dtype)
    solid["pos"] = pos.astype(np.float32)
    solid["color"] = color_u32.reshape(count)

    solid.tofile(os.path.join(out_dir, "vertices_solid.bin"))

    # TEXTURED
    textured_dtype = np.dtype([
        ("pos", np.float32, (3,)),
        ("uv",  np.float32, (2,)),
    ])

    textured = np.zeros(count, dtype=textured_dtype)
    textured["pos"] = pos.astype(np.float32)
    textured["uv"]  = uv.astype(np.float32)

    textured.tofile(os.path.join(out_dir, "vertices_textured.bin"))

    # PBR
    pbr_dtype = np.dtype([
        ("pos",     np.float32, (3,)),
        ("normal",  np.float32, (3,)),
        ("tangent", np.float32, (4,)),
        ("uv",      np.float32, (2,)),
    ])

    pbr = np.zeros(count, dtype=pbr_dtype)
    pbr["pos"]     = pos.astype(np.float32)
    pbr["normal"]  = norm.astype(np.float32)
    pbr["tangent"] = tangent.astype(np.float32)
    pbr["uv"]      = uv.astype(np.float32)

    pbr.tofile(os.path.join(out_dir, "vertices_pbr.bin"))

    # INDICES
    if geo_data.get("indices") is not None:
        geo_data["indices"].astype(np.uint32).tofile(os.path.join(out_dir, "indices.bin"))


def load_glb(path: str):
    """Load GLB and return (gltf, blob)."""
    gltf = GLTF2().load(path)
    blob = gltf.binary_blob()
    return gltf, blob


def parse_and_save(glb_path: str, mesh_name: str = None, out_dir: str = '.'):
    gltf, blob = load_glb(glb_path)
    geometry = parse_geometry(gltf, blob, mesh_name)
    save_binary_data(geometry, out_dir)
    return geometry
