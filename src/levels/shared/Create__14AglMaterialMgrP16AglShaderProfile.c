/* Create__14AglMaterialMgrP16AglShaderProfile -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a material and gives it the shader profile.
 */

struct AglShaderProfile;

typedef struct AglMaterial {
    char pad_00[0x10];
    struct AglShaderProfile *profile;       /* 0x10 */
} AglMaterial;

extern AglMaterial *Create__14AglMaterialMgr(void);

AglMaterial *Create__14AglMaterialMgrP16AglShaderProfile(struct AglShaderProfile *profile)
{
    AglMaterial *material = Create__14AglMaterialMgr();

    material->profile = profile;
    return material;
}
