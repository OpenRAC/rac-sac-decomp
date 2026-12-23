/* CreateShaderData__24AglRenderLightShaderDataP8AglLightRC4AMtx -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Unimplemented stub: logs a diagnostic the first time it is called.
 *
 * Adapted from rac-sac-decomp src/levels/shared/agxSetAlphaBlend__F12AgxBlendModeT010AgxBlendOp.c.
 */

struct ApeLog;
struct AglRenderLightShaderData;
struct AglLight;
struct AMtx;

/* the function-local static "done" flag; its symbol name is not a C identifier */
extern signed char D_FE_0025670B;
extern struct ApeLog D_FE_00126D78;
extern const char D_FE_001281E8[];
extern const char D_FE_00128218[];

extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void CreateShaderData__24AglRenderLightShaderDataP8AglLightRC4AMtx(struct AglRenderLightShaderData *self, struct AglLight *light, const struct AMtx *matrix)
{
    if (!D_FE_0025670B) {
        D_FE_0025670B = 1;
        Printf__6ApeLogPCce(&D_FE_00126D78, D_FE_001281E8, 0x88, D_FE_00128218);
    }
}
