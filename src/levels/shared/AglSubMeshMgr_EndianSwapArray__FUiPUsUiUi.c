/* AglSubMeshMgr_EndianSwapArray__FUiPUsUiUi -- 264 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reverses the byte order of one to four 16-bit values in each of a run of strided
 * vertex elements. As in the retail code, each swapped value is also kept in a register
 * that nothing reads afterwards.
 */

typedef union Swap16 {
    unsigned short value;
    unsigned char byte[2];
} Swap16;

extern unsigned short *ApePtrAdd__H1ZUs_PX01Ui_PX01(unsigned short *ptr, unsigned int offset);

static __inline__ void EndianSwap(unsigned short *value)
{
    const unsigned char *src = (const unsigned char *)value;
    Swap16 swapped;

    swapped.byte[1] = src[0];
    swapped.byte[0] = src[1];
    *value = swapped.value;
}

void AglSubMeshMgr_EndianSwapArray__FUiPUsUiUi(unsigned int count, unsigned short *data,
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
        data = ApePtrAdd__H1ZUs_PX01Ui_PX01(data, stride);
    }
}
