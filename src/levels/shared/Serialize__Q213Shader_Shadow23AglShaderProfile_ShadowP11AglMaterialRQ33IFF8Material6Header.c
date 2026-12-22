/* Serialize__Q213Shader_Shadow23AglShaderProfile_ShadowP11AglMaterialRQ33IFF8Material6Header -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tags the header of a material with the hash of the shadow profile's name, "Debug".
 */

struct AglShaderProfile;
struct AglMaterial;

typedef struct ProfileKey {
    unsigned int hash;              /* 0x00 */
    char pad_04[0xC];
} ProfileKey;

typedef struct MaterialHeader {
    char pad_00[0x50];
    unsigned int profile;           /* 0x50 */
} MaterialHeader;

extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern const char D_FE_00136810[];

int Serialize__Q213Shader_Shadow23AglShaderProfile_ShadowP11AglMaterialRQ33IFF8Material6Header(
    struct AglShaderProfile *self, struct AglMaterial *material, MaterialHeader *header)
{
    ProfileKey key;

    key.hash = GenerateHash32__7ApeHashPCc(D_FE_00136810);
    header->profile = key.hash;
    return 0;
}
