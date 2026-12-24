/* func_L01_16AFB8 -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Binds the particle textures of an effect to its materials and keeps the
 * resulting material handles; the fourth material is optional.
 */

typedef struct {
    int texture;           /* 0x0 */
    unsigned int material; /* 0x4 */
} TextureSlot;

typedef struct {
    int unk_00;          /* 0x00 */
    TextureSlot slot[4]; /* 0x04 */
} EffectTextures;

typedef struct {
    unsigned int material[4]; /* 0x0 */
} EffectMaterials;

extern int g_ParticleTextureHandles[];
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);

void func_L01_16AFB8(EffectMaterials *self, const EffectTextures *textures) {
    int handle0 = g_ParticleTextureHandles[textures->slot[0].texture];
    int handle1 = g_ParticleTextureHandles[textures->slot[1].texture];
    int handle2 = g_ParticleTextureHandles[textures->slot[2].texture];
    int handle3 = g_ParticleTextureHandles[textures->slot[3].texture];

    self->material[0] = DRAW_SetMaterialTexHandle__FUii(textures->slot[0].material, handle0);
    self->material[1] = DRAW_SetMaterialTexHandle__FUii(textures->slot[1].material, handle1);
    self->material[2] = DRAW_SetMaterialTexHandle__FUii(textures->slot[2].material, handle2);
    self->material[3] = textures->slot[3].material != 0
        ? DRAW_SetMaterialTexHandle__FUii(textures->slot[3].material, handle3) : 0;
}
