/* SetLOD__10AglTexturefff -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs the texture level-of-detail setter diagnostic. The level values are
 * not used by the retail body.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GlobalSound_Init__Fv.c.
 */

struct ApeLog;

extern struct ApeLog D_FE_00129BB8;
extern const char D_FE_0012AE00[];
extern const char D_FE_0012AE28[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void SetLOD__10AglTexturefff(void *self, float lod0, float lod1, float lod2)
{
    Printf__6ApeLogPCce(&D_FE_00129BB8, D_FE_0012AE00, 0x29, D_FE_0012AE28);
}
