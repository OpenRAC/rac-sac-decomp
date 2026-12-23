/* AddRenderState__9AglShaderP11AglMaterial -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Unimplemented stub: logs a diagnostic the first time it is called.
 *
 * Adapted from rac-sac-decomp src/levels/shared/agxSetAlphaBlend__F12AgxBlendModeT010AgxBlendOp.c.
 */

struct ApeLog;
struct AglShader;
struct AglMaterial;

/* the function-local static "done" flag; its symbol name is not a C identifier */
extern signed char D_FE_00256707;
extern struct ApeLog D_FE_00126D78;
extern const char D_FE_00128018[];
extern const char D_FE_00128098[];

extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void AddRenderState__9AglShaderP11AglMaterial(struct AglShader *self, struct AglMaterial *material)
{
    if (!D_FE_00256707) {
        D_FE_00256707 = 1;
        Printf__6ApeLogPCce(&D_FE_00126D78, D_FE_00128018, 0x1B, D_FE_00128098);
    }
}
