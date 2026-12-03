/* FE.REL 0x0EC640, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x0EC649.
 * Resolve the mesh result type from a consumer and recover the original two
 * table lookups.
 */

/* Look up a mesh through the selected level-of-detail record. */

struct Mesh;
struct Mesh *GetMesh__10ApeGeomDefUiUi(unsigned char *self, unsigned int level,
                                      unsigned int index)
{
    unsigned char *levelEntry = self + level * 8;
    int table = *(const int *)(levelEntry + 0x7C);
    unsigned char *meshEntry = (unsigned char *)(unsigned int)(table + index * 8);
    int mesh = *(const int *)(meshEntry + 0x10);

    return (struct Mesh *)(unsigned int)mesh;
}
