from config.config_data import CONFIG_DATA
from gltf_importer.parser import parse_and_save_from_res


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


if __name__ == "__main__":
    main()
