/* AglSubMeshMgr_DumpArray__FUiPfUiUi -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prints an array of float vectors, one element on each line of the log.
 */

extern const char D_FE_00128E90[];
extern const char D_FE_00128E98[];
extern const char D_FE_00128EA0[];

extern void Printf__6ApeLogPCce(const char *format, ...);
extern void Printf_NoIndent__6ApeLogPCce(const char *format, ...);
extern long long fptodp(float x);
extern float *ApePtrAdd__H1Zf_PX01Ui_PX01(float *ptr, unsigned int offset);

void AglSubMeshMgr_DumpArray__FUiPfUiUi(unsigned int count, float *values, unsigned int size, unsigned int stride)
{
    while (count--) {
        unsigned int i;

        Printf__6ApeLogPCce(D_FE_00128E90);
        for (i = 0; i < size; i++)
            Printf_NoIndent__6ApeLogPCce(D_FE_00128E98, fptodp(values[i]));
        Printf__6ApeLogPCce(D_FE_00128EA0);
        values = ApePtrAdd__H1Zf_PX01Ui_PX01(values, stride);
    }
}
