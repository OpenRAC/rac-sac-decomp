/* agxDisableAlphaTest__Fv -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Unimplemented stub: logs a diagnostic the first time it is called.
 *
 * Adapted from rac-sac-decomp src/levels/shared/agxSetAlphaBlend__F12AgxBlendModeT010AgxBlendOp.c.
 */

/* the function-local static "done" flag; its symbol name is not a C identifier */
extern signed char D_FE_002566EC;
extern const char D_FE_00126D78[];
extern const char D_FE_00127960[];
extern const char D_FE_00127AB0[];

extern void Printf__6ApeLogPCce(const char *format, ...);

void agxDisableAlphaTest__Fv(void)
{
    if (!D_FE_002566EC) {
        D_FE_002566EC = 1;
        Printf__6ApeLogPCce(D_FE_00126D78, D_FE_00127960, 0x60, D_FE_00127AB0);
    }
}
