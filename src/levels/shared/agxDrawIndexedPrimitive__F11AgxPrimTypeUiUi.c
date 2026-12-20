/* agxDrawIndexedPrimitive__F11AgxPrimTypeUiUi -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs the indexed-draw "not implemented" diagnostic once; the arguments are
 * unused.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Serialize__Q216Shader_SelfLight26AglShaderProfile_SelfLightP11AglMaterialRQ33IFF8Material6Header.c.
 */

struct ApeLog;

/* The function's static "done" flag (retail name
 * _45agxDrawIndexedPrimitive__F11AgxPrimTypeUiUi.0$done, not a C identifier). */
extern signed char D_FE_00256701;

extern struct ApeLog D_FE_00126D78;
extern const char D_FE_00127E70[];
extern const char D_FE_00127E90[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void agxDrawIndexedPrimitive__F11AgxPrimTypeUiUi(int type, unsigned int first, unsigned int count)
{
    if (!D_FE_00256701) {
        D_FE_00256701 = 1;
        Printf__6ApeLogPCce(&D_FE_00126D78, D_FE_00127E70, 0x12, D_FE_00127E90);
    }
}
