/* FE.REL 0x0EC640, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x0EC649 (28 bytes linked). Recover the original
 * source form for the first differing operation before retrying.
 */

/* Read a mesh address from the indexed level-of-detail record. */

unsigned int GetMesh__10ApeGeomDefUiUi(
    const unsigned char *self, unsigned int level, unsigned int mesh)
{
    const unsigned char *levelEntry = self + level * 8;
    unsigned int tableAddress = *(const unsigned int *)(levelEntry + 0x7C);
    const unsigned char *meshEntry = (const unsigned char *)(tableAddress + mesh * 8);

    return *(const unsigned int *)(meshEntry + 0x10);
}
