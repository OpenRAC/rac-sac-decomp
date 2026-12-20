/* _Flush__3Agl -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs the flush diagnostic once.
 */

/* Adapted from rac-sac-decomp src/levels/shared/Serialize__Q216Shader_SelfLight26AglShaderProfile_SelfLightP11AglMaterialRQ33IFF8Material6Header.c. */

struct ApeLog;

extern signed char D_FE_0022650C;
extern struct ApeLog D_FE_00129BB8;
extern const char D_FE_0012B0E8[];
extern const char D_FE_0012B4F8[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void _Flush__3Agl(void)
{
    if (!D_FE_0022650C) {
        D_FE_0022650C = 1;
        Printf__6ApeLogPCce(&D_FE_00129BB8, D_FE_0012B0E8, 0x62F, D_FE_0012B4F8);
    }
}
