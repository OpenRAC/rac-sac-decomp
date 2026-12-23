/* Load__9AglShaderPCcT1PC17AglShaderParamDef -- 72 bytes.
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
struct AglShaderParamDef;

/* the function-local static "done" flag; its symbol name is not a C identifier */
extern signed char D_FE_00256706;
extern struct ApeLog D_FE_00135148;
extern const char D_FE_001363E8[];
extern const char D_FE_00136410[];

extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void Load__9AglShaderPCcT1PC17AglShaderParamDef(struct AglShader *self, const char *name, const char *path, const struct AglShaderParamDef *params)
{
    if (!D_FE_00256706) {
        D_FE_00256706 = 1;
        Printf__6ApeLogPCce(&D_FE_00135148, D_FE_001363E8, 0x1A, D_FE_00136410);
    }
}
