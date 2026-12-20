/* Load__Q214Shader_Outline24AglShaderProfile_Outline -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs the outline shader load diagnostic once.
 */

struct ApeLog;

extern signed char D_FE_00251C4C;
extern struct ApeLog D_FE_00135148;
extern const char D_FE_00137260[];
extern const char D_FE_00137328[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void Load__Q214Shader_Outline24AglShaderProfile_Outline(void *self)
{
    if (!D_FE_00251C4C) {
        D_FE_00251C4C = 1;
        Printf__6ApeLogPCce(&D_FE_00135148, D_FE_00137260, 0x4F, D_FE_00137328);
    }
}
