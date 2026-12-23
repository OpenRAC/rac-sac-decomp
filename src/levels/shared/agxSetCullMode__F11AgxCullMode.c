/* agxSetCullMode__F11AgxCullMode -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Unimplemented stub: logs a diagnostic the first time it is called.
 *
 * Adapted from rac-sac-decomp src/levels/shared/agxSetAlphaBlend__F12AgxBlendModeT010AgxBlendOp.c.
 */

/* the function-local static "done" flag; its symbol name is not a C identifier */
extern signed char D_FE_002566E5;
extern const char D_FE_00126D78[];
extern const char D_FE_00127960[];
extern const char D_FE_00127988[];

extern void Printf__6ApeLogPCce(const char *format, ...);

void agxSetCullMode__F11AgxCullMode(int mode)
{
    if (!D_FE_002566E5) {
        D_FE_002566E5 = 1;
        Printf__6ApeLogPCce(D_FE_00126D78, D_FE_00127960, 0x11, D_FE_00127988);
    }
}
