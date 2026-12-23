/* AglSubMeshMgr_DumpArray__FUiPsUsUiUi -- 368 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prints an array of short vectors, one element on each line of the log. When
 * a number of fraction bits is given, the scaled values follow the raw ones.
 */

extern const char D_FE_00128E90[];
extern const char D_FE_00128E98[];      /* "%f " */
extern const char D_FE_00128EA0[];
extern const char D_FE_00128EA8[];      /* "%d " */
extern const char D_FE_00128EB0[];

extern void Printf__6ApeLogPCce(const char *format, ...);
extern void Printf_NoIndent__6ApeLogPCce(const char *format, ...);
extern short *ApePtrAdd__H1Zs_PX01Ui_PX01(short *base, unsigned int bytes);

void AglSubMeshMgr_DumpArray__FUiPsUsUiUi(unsigned int count, short *values, unsigned short bits,
                                          unsigned int components, unsigned int stride)
{
    unsigned int i;

    while (count--) {
        int max = (1 << bits) - 1;

        Printf__6ApeLogPCce(D_FE_00128E90);
        for (i = 0; i < components; i++) {
            Printf_NoIndent__6ApeLogPCce(D_FE_00128EA8, values[i]);
        }
        if (bits != 0) {
            Printf_NoIndent__6ApeLogPCce(D_FE_00128EB0);
            for (i = 0; i < components; i++) {
                Printf_NoIndent__6ApeLogPCce(D_FE_00128E98, values[i] * (1.0f / max));
            }
        }
        Printf__6ApeLogPCce(D_FE_00128EA0);
        values = ApePtrAdd__H1Zs_PX01Ui_PX01(values, stride);
    }
}
