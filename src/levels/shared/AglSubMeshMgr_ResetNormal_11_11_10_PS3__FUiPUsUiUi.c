/* AglSubMeshMgr_ResetNormal_11_11_10_PS3__FUiPUsUiUi -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes the default packed 11:11:10 normal, as two halfwords, into each of
 * a run of strided vertices.
 */

extern unsigned short *ApePtrAdd__H1ZUs_PX01Ui_PX01(unsigned short *ptr, unsigned int offset);

void AglSubMeshMgr_ResetNormal_11_11_10_PS3__FUiPUsUiUi(unsigned int count, unsigned short *normal,
                                                        unsigned int format, unsigned int stride)
{
    unsigned int packed = 0x000FFC00;

    while (count--) {
        normal[0] = packed;
        normal[1] = packed >> 16;
        normal = ApePtrAdd__H1ZUs_PX01Ui_PX01(normal, stride);
    }
}
