/* AglSubMeshMgr_DumpArray__FUiPUcUiUi -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prints an array of elements, one line of numbers for each element.
 */

extern const char D_FE_00128E90[];
extern const char D_FE_00128EA0[];
extern const char D_FE_00128EA8[];      /* "%d " */

extern void Printf__6ApeLogPCce(const char *format, ...);
extern void Printf_NoIndent__6ApeLogPCce(const char *format, ...);
extern unsigned char *ApePtrAdd__H1ZUc_PX01Ui_PX01(unsigned char *base, unsigned int bytes);

void AglSubMeshMgr_DumpArray__FUiPUcUiUi(unsigned int count, unsigned char *values, unsigned int components, unsigned int stride)
{
    unsigned int i;

    while (count--) {
        Printf__6ApeLogPCce(D_FE_00128E90);
        for (i = 0; i < components; i++) {
            Printf_NoIndent__6ApeLogPCce(D_FE_00128EA8, values[i]);
        }
        Printf__6ApeLogPCce(D_FE_00128EA0);
        values = ApePtrAdd__H1ZUc_PX01Ui_PX01(values, stride);
    }
}
