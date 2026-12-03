struct ApeGeomDef;
struct Mesh;

struct Mesh *GetMesh__10ApeGeomDefUiUi(
    const struct ApeGeomDef *geometry, unsigned int group, unsigned int mesh)
{
    unsigned int group_offset = group * 8;
    unsigned int mesh_offset = mesh * 8;
    unsigned int group_base = group_offset + (unsigned int)geometry;
    unsigned int mesh_table = *(const unsigned int *)(group_base + 0x7C);
    unsigned int entry = mesh_offset + mesh_table;

    return *(struct Mesh *const *)(entry + 0x10);
}
