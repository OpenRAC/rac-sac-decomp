/* CreateMaterial__10AglPrimMgrP10AglTexture -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a primitive material. The shader profile is looked up by a hash
 * name; when a texture is given it is added to the new material.
 */

typedef struct AglMaterialBase AglMaterialBase;
typedef struct AglShaderProfile AglShaderProfile;
typedef struct AglTexture AglTexture;

typedef struct ApeHashStr {
    unsigned int hash;           /* 0x00 */
} ApeHashStr;

extern char D_FE_00128D20[];
extern char D_FE_00128D10[];

extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern AglShaderProfile *Find__16AglShaderProfileRC10ApeHashStr(const ApeHashStr *key);
extern AglMaterialBase *Create__14AglMaterialMgrP16AglShaderProfile(AglShaderProfile *profile);
extern void AddTexture__15AglMaterialBaseP10AglTexture(AglMaterialBase *self, AglTexture *texture);

AglMaterialBase *CreateMaterial__10AglPrimMgrP10AglTexture(AglTexture *texture)
{
    ApeHashStr key;
    AglMaterialBase *material;

    if (texture) {
        key.hash = GenerateHash32__7ApeHashPCc(D_FE_00128D20);
        material = Create__14AglMaterialMgrP16AglShaderProfile(Find__16AglShaderProfileRC10ApeHashStr(&key));
        AddTexture__15AglMaterialBaseP10AglTexture(material, texture);
    } else {
        key.hash = GenerateHash32__7ApeHashPCc(D_FE_00128D10);
        material = Create__14AglMaterialMgrP16AglShaderProfile(Find__16AglShaderProfileRC10ApeHashStr(&key));
    }
    return material;
}
