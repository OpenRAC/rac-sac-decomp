/* agxSetColorWrite__FUi12AgxWriteMask -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs a one-time diagnostic the first time it is called; the arguments are unused.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Serialize__Q216Shader_SelfLight26AglShaderProfile_SelfLightP11AglMaterialRQ33IFF8Material6Header.c.
 */

struct ApeLog;

extern signed char D_FE_002566EE;
extern struct ApeLog D_FE_00129BB8;
extern const char D_FE_0012A7A0[];
extern const char D_FE_0012A940[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void agxSetColorWrite__FUi12AgxWriteMask(unsigned int mode, unsigned int mask)
{
    if (!D_FE_002566EE) {
        D_FE_002566EE = 1;
        Printf__6ApeLogPCce(&D_FE_00129BB8, D_FE_0012A7A0, 0x77, D_FE_0012A940);
    }
}
