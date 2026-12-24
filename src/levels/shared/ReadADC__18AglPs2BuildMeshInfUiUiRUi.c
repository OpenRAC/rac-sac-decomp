/* ReadADC__18AglPs2BuildMeshInfUiUiRUi -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the restart flag (0x8000) of one mesh index through the output word.
 * An index equal to the one before it also counts as a restart.
 *
 * The retail code has the same restart body twice, once for a count below two and
 * once for the repeated index.
 */

struct AglPs2BuildMeshInf {
    char pad_00[0xC];
    unsigned short *indices;    /* 0x0C */
    char pad_10[0x3C];
    unsigned int flags;         /* 0x4C */
};

int ReadADC__18AglPs2BuildMeshInfUiUiRUi(struct AglPs2BuildMeshInf *self, unsigned int count,
                                         unsigned int index, unsigned int *adc)
{
    unsigned int value;
    unsigned int previous;

    if (self->flags & 1) {
        return 0;
    }
    value = self->indices[index];
    *adc = value & 0x8000;
    if (value & 0x8000) {
        return value & 0x8000;
    }
    if (count < 2) {
        *adc = 0x8000;
        return 0x8000;
    }
    previous = self->indices[index - 1] & 0x7FFF;
    if ((self->indices[index] & 0x7FFF) == previous) {
        *adc = 0x8000;
        return 0x8000;
    }
    return 0;
}
