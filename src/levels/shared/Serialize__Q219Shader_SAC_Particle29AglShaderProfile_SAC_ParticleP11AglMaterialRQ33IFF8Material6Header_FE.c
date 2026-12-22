/* Serialize__Q219Shader_SAC_Particle29AglShaderProfile_SAC_ParticleP11AglMaterialRQ33IFF8Material6Header -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Marks the material header as a particle material; nothing else is saved.
 */

typedef struct MaterialHeader {
    char pad_00[0x50];
    unsigned int profile;                   /* 0x50 */
} MaterialHeader;

extern const char D_FE_00137440[];
extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);

int Serialize__Q219Shader_SAC_Particle29AglShaderProfile_SAC_ParticleP11AglMaterialRQ33IFF8Material6Header(void *self, void *material, MaterialHeader *header)
{
    header->profile = GenerateHash32__7ApeHashPCc(D_FE_00137440);
    return 0;
}
