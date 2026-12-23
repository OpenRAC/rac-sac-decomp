/* AglSubMeshMgr_EndianSwapArray__FUiPUiUiUi -- 476 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reverses the byte order of one to four words in each of a run of strided
 * vertex elements.
 */

typedef union Swap32 {
    unsigned int value;
    unsigned char byte[4];
} Swap32;

extern unsigned int *ApePtrAdd__H1ZUi_PX01Ui_PX01(unsigned int *ptr, unsigned int offset);

static __inline__ void EndianSwap(unsigned int *value)
{
    const unsigned char *src = (const unsigned char *)value;
    Swap32 swapped;

    swapped.byte[3] = src[0];
    swapped.byte[2] = src[1];
    swapped.byte[1] = src[2];
    swapped.byte[0] = src[3];
    *value = swapped.value;
}

void AglSubMeshMgr_EndianSwapArray__FUiPUiUiUi(unsigned int count, unsigned int *data,
                                               unsigned int components, unsigned int stride)
{
    while (count--) {
        EndianSwap(&data[0]);
        if (components >= 2) {
            EndianSwap(&data[1]);
        }
        if (components >= 3) {
            EndianSwap(&data[2]);
        }
        if (components >= 4) {
            EndianSwap(&data[3]);
        }
        data = ApePtrAdd__H1ZUi_PX01Ui_PX01(data, stride);
    }
}
