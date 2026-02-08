import os

from config.config_data import CONFIG_DATA
from config.texture_types import get_texture_type
from gltf_importer.parser import parse_and_save_from_res
from texture_converter import convert_texture


def main():
    # print("=== Configuration Data ===\n")
    # print(CONFIG_DATA)
    
    # print("\n=== Texture Types ===")
    # for tex in CONFIG_DATA.texture_types:
    #     print(f"  {tex.type}: {tex.channels} ch, {tex.compression} @ {tex.gpu_format}")
    
    # print("\n=== Vertex Types ===")
    # for vert in CONFIG_DATA.vertex_types:
    #     print(f"  {vert.type}: {len(vert.attributes)} attributes")
    
    # print("\n=== Material Types ===")
    # for mat in CONFIG_DATA.material_types:
    #     print(f"  {mat.type}: {len(mat.textures)} textures, vertex={mat.vertex_type}")
    
    # print("\n=== Render Objects ===")
    # for idx, obj in enumerate(CONFIG_DATA.render_objects):
    #     print(f"  Object {idx}: {len(obj.lods)} LOD levels")
    
    # print("\n=== Mesh Attribute Mapping ===")
    # for attr, semantic in CONFIG_DATA.mesh_attribute_mapping.items():
    #     print(f"  {attr} -> {semantic}")

    print("\n=== Parse GLB and Save Binaries ===")
    paths = parse_and_save_from_res("meshes/mesh.glb")
    for key, path in paths.items():
        print(f"  {key}: {path}")

    print("\n=== Convert Texture and Save Binaries ===")
    texture_rel_path = "textures/albedo.png"
    texture_type_name = "texture_albedo"
    input_path = os.path.join("res", texture_rel_path)
    output_dir = "res_final"

    if os.path.exists(input_path):
        texture_type = get_texture_type(texture_type_name)
        size_to_data = convert_texture(input_path, texture_type)

        os.makedirs(output_dir, exist_ok=True)
        for size, data in size_to_data.items():
            output_name = f"{os.path.splitext(os.path.basename(texture_rel_path))[0]}_{size}.bin"
            output_path = os.path.join(output_dir, output_name)
            with open(output_path, "wb") as f:
                f.write(data)
            print(f"  saved: {output_path}")
    else:
        print(f"  texture not found: {input_path}")

    

if __name__ == "__main__":
    main()
