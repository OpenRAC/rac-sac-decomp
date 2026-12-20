/* agxSetOrthoMatrix__Fffffffi -- 72 bytes.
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
extern signed char D_FE_00256705;
extern struct ApeLog D_FE_00126D78;
extern const char D_FE_00127E70[];
extern const char D_FE_00127F70[];

extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void agxSetOrthoMatrix__Fffffffi(float left, float right, float bottom, float top,
                                 float znear, float zfar, float scale, int flag)
{
    if (!D_FE_00256705) {
        D_FE_00256705 = 1;
        Printf__6ApeLogPCce(&D_FE_00126D78, D_FE_00127E70, 0x4A, D_FE_00127F70);
    }
}
