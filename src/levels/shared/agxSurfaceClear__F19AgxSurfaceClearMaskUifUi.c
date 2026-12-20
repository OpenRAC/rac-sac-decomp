/* agxSurfaceClear__F19AgxSurfaceClearMaskUifUi -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Unimplemented stub: logs a diagnostic the first time it is called.
 *
 * Adapted from rac-sac-decomp src/levels/shared/agxSetAlphaBlend__F12AgxBlendModeT010AgxBlendOp.c.
 */

struct ApeLog;

/* the function-local static "done" flag; its symbol name is not a C identifier */
extern signed char D_FE_002566E2;
extern struct ApeLog D_FE_00129BB8;
extern const char D_FE_0012A4E8[];
extern const char D_FE_0012A6B8[];

extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void agxSurfaceClear__F19AgxSurfaceClearMaskUifUi(int mask, unsigned int color, float depth,
    unsigned int stencil)
{
    if (!D_FE_002566E2) {
        D_FE_002566E2 = 1;
        Printf__6ApeLogPCce(&D_FE_00129BB8, D_FE_0012A4E8, 0x46, D_FE_0012A6B8);
    }
}
