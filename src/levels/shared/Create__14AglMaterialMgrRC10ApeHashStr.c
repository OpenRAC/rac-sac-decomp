/* Create__14AglMaterialMgrRC10ApeHashStr -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a material for the shader with the given name, or warns and returns
 * null when there is no such shader.
 */

typedef struct ApeHashStr ApeHashStr;
typedef struct AglShaderProfile AglShaderProfile;
typedef struct AglMaterialBase AglMaterialBase;

extern const char D_FE_00128CE8[];
extern const char D_FE_00126D70[];

extern AglShaderProfile *Find__16AglShaderProfileRC10ApeHashStr(const ApeHashStr *key);
extern AglMaterialBase *Create__14AglMaterialMgrP16AglShaderProfile(AglShaderProfile *profile);
extern void Warn__6ApeLogPCce(const char *format, ...);

AglMaterialBase *Create__14AglMaterialMgrRC10ApeHashStr(const ApeHashStr *name)
{
    AglShaderProfile *profile = Find__16AglShaderProfileRC10ApeHashStr(name);

    if (profile != 0)
        return Create__14AglMaterialMgrP16AglShaderProfile(profile);
    Warn__6ApeLogPCce(D_FE_00128CE8, D_FE_00126D70);
    return 0;
}
