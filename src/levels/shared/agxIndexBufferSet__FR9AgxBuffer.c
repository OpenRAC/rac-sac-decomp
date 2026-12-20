/* agxIndexBufferSet__FR9AgxBuffer -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs the index buffer diagnostic once, on the first call; later calls do
 * nothing. The buffer argument is not used.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Serialize__Q216Shader_SelfLight26AglShaderProfile_SelfLightP11AglMaterialRQ33IFF8Material6Header.c.
 */

extern signed char D_FE_002566BB;
extern char D_FE_00126D78[];
extern const char D_FE_00126D98[];
extern const char D_FE_00126E70[];
extern void Printf__6ApeLogPCce(char *log, const char *format, ...);

void agxIndexBufferSet__FR9AgxBuffer(void *buffer)
{
    if (!D_FE_002566BB) {
        D_FE_002566BB = 1;
        Printf__6ApeLogPCce(D_FE_00126D78, D_FE_00126D98, 0x9E, D_FE_00126E70);
    }
}
