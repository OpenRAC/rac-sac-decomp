/* FE.REL 0x0EC640, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x0EC649 (28 bytes linked). Recover the original
 * source form for the first differing operation before retrying.
 */

struct ApeGeomDef;
struct Mesh;

struct Mesh *GetMesh__10ApeGeomDefUiUi(
    const struct ApeGeomDef *geometry, unsigned int group, unsigned int mesh)
{
    const unsigned char *group_table = (const unsigned char *)geometry + 8 * group;
    const unsigned char *mesh_table = *(const unsigned char *const *)(group_table + 0x7C);
    const unsigned char *entry = mesh_table + 8 * mesh;

    return *(struct Mesh *const *)(entry + 0x10);
}
