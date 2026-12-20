/* agxSetAlphaBlend__F12AgxBlendModeT010AgxBlendOp -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Unimplemented stub: logs a diagnostic the first time it is called.
 */

struct ApeLog;

/* the function-local static "done" flag; its symbol name is not a C identifier */
extern signed char D_FE_002566EA;
extern struct ApeLog D_FE_00126D78;
extern const char D_FE_00127960[];
extern const char D_FE_00127A30[];

extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void agxSetAlphaBlend__F12AgxBlendModeT010AgxBlendOp(int src, int dst, int op)
{
    if (!D_FE_002566EA) {
        D_FE_002566EA = 1;
        Printf__6ApeLogPCce(&D_FE_00126D78, D_FE_00127960, 0x47, D_FE_00127A30);
    }
}
