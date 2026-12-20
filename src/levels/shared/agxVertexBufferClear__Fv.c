/* agxVertexBufferClear__Fv -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs the vertex buffer clear diagnostic once.
 *
 * Adapted from sac src/levels/shared/Serialize__Q216Shader_SelfLight26AglShaderProfile_SelfLightP11AglMaterialRQ33IFF8Material6Header.c.
 */

struct ApeLog;

extern signed char D_FE_002566BA;
extern struct ApeLog D_FE_00126D78;
extern const char D_FE_00126D98[];
extern const char D_FE_00126E50[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void agxVertexBufferClear__Fv(void)
{
    if (!D_FE_002566BA) {
        D_FE_002566BA = 1;
        Printf__6ApeLogPCce(&D_FE_00126D78, D_FE_00126D98, 0x70, D_FE_00126E50);
    }
}
