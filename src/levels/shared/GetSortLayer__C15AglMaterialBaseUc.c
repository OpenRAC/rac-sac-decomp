/* GetSortLayer__C15AglMaterialBaseUc -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the explicit sort layer, or a default layer chosen from the material flags and the requested pass.
 */

typedef struct AglMaterialBase {
    char pad_00[0x29];
    unsigned char sortLayer; /* 0x29 */
    char pad_2A[0x2E];
    unsigned int flags58;    /* 0x58 */
} AglMaterialBase;

int GetSortLayer__C15AglMaterialBaseUc(const AglMaterialBase *self, unsigned char pass)
{
    if (self->sortLayer != 0)
        return self->sortLayer;
    if (self->flags58 & 1)
        return 3;
    if (pass == 0xFF)
        return 0;
    return 3;
}
