/* agxVertexShaderSet__FRCP16_AgxVertexShader -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Unimplemented stub: logs a diagnostic the first time it is called.
 * Adapted from rac-sac-decomp src/levels/shared/agxSetAlphaBlend__F12AgxBlendModeT010AgxBlendOp.c.
 */

struct ApeLog;
struct _AgxVertexShader;

/* the function-local static "done" flag; its symbol name is not a C identifier */
extern signed char D_FE_002566BF;
extern struct ApeLog D_FE_00126D78;
extern const char D_FE_00126EC0[];
extern const char D_FE_00126F70[];

extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void agxVertexShaderSet__FRCP16_AgxVertexShader(struct _AgxVertexShader *const *shader)
{
    if (!D_FE_002566BF) {
        D_FE_002566BF = 1;
        Printf__6ApeLogPCce(&D_FE_00126D78, D_FE_00126EC0, 0x2A, D_FE_00126F70);
    }
}
