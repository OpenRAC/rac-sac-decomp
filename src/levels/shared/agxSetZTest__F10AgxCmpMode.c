/* agxSetZTest__F10AgxCmpMode -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Unimplemented stub: logs a diagnostic the first time it is called.
 *
 * Adapted from rac-sac-decomp src/levels/shared/agxSetAlphaBlend__F12AgxBlendModeT010AgxBlendOp.c.
 */

/* the function-local static "done" flag; its symbol name is not a C identifier */
extern signed char D_FE_002566E7;
extern const char D_FE_00129BB8[];
extern const char D_FE_0012A7A0[];
extern const char D_FE_0012A810[];

extern void Printf__6ApeLogPCce(const char *format, ...);

void agxSetZTest__F10AgxCmpMode(int mode)
{
    if (!D_FE_002566E7) {
        D_FE_002566E7 = 1;
        Printf__6ApeLogPCce(D_FE_00129BB8, D_FE_0012A7A0, 0x26, D_FE_0012A810);
    }
}
