/* Clone__15AglMaterialBase -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a new material with the same shader profile and copies this
 * material into it.
 */

typedef struct AglShaderProfile AglShaderProfile;

typedef struct AglMaterialBase {
    char pad_00[0x10];
    AglShaderProfile *profile;  /* 0x10 */
} AglMaterialBase;

extern AglMaterialBase *Create__14AglMaterialMgrP16AglShaderProfile(AglShaderProfile *profile);
extern void Copy__15AglMaterialBaseRC15AglMaterialBase(AglMaterialBase *self,
                                                       const AglMaterialBase *other);

AglMaterialBase *Clone__15AglMaterialBase(AglMaterialBase *self)
{
    AglMaterialBase *material = Create__14AglMaterialMgrP16AglShaderProfile(self->profile);

    Copy__15AglMaterialBaseRC15AglMaterialBase(material, self);
    return material;
}
