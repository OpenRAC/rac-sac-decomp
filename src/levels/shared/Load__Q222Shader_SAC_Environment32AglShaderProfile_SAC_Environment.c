/* Load__Q222Shader_SAC_Environment32AglShaderProfile_SAC_Environment -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Unimplemented stub: logs a diagnostic the first time it is called.
 *
 * Adapted from rac-sac-decomp src/levels/shared/agxSetAlphaBlend__F12AgxBlendModeT010AgxBlendOp.c.
 */

struct ApeLog;
struct AglShaderProfile_SAC_Environment;

/* the function-local static "done" flag; its symbol name is not a C identifier */
extern signed char D_FE_00251C52;
extern struct ApeLog D_FE_00135148;
extern const char D_FE_00137568[];
extern const char D_FE_00137660[];

extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void Load__Q222Shader_SAC_Environment32AglShaderProfile_SAC_Environment(struct AglShaderProfile_SAC_Environment *self)
{
    if (!D_FE_00251C52) {
        D_FE_00251C52 = 1;
        Printf__6ApeLogPCce(&D_FE_00135148, D_FE_00137568, 0x51, D_FE_00137660);
    }
}
