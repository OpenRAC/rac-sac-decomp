/* AddRenderState__11AglMaterialP9AglShader -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Binds the material's textures to their samplers and lets the shader, or the
 * material's own default one, add its render state.
 */

typedef struct AglMaterialAnim AglMaterialAnim;
typedef struct AglMaterial AglMaterial;
typedef struct AglShader AglShader;

typedef struct AglShaderVTable {
    char pad_00[0x10];
    short applyDelta;                               /* 0x10 */
    short applyIndex;                               /* 0x12 */
    void (*apply)(void *self, AglMaterial *material); /* 0x14 */
} AglShaderVTable;

struct AglShader {
    char pad_00[0x8];
    const AglShaderVTable *vtable;                  /* 0x08 */
};

typedef struct AglTexture {
    char pad_00[0x38];
    char sampler[0x80];                             /* 0x38 */
    unsigned short minFilter;                       /* 0xB8 */
    unsigned short magFilter;                       /* 0xBA */
    unsigned short mipFilter;                       /* 0xBC */
    unsigned short wrapS;                           /* 0xBE */
    unsigned short wrapT;                           /* 0xC0 */
} AglTexture;

typedef struct AglMaterialSource {
    char pad_00[0x8];
    AglShader **shaders;                            /* 0x08 */
} AglMaterialSource;

struct AglMaterial {
    char pad_00[0x10];
    AglMaterialSource *source;                      /* 0x10 */
    AglTexture *textures[5];                        /* 0x14 */
    unsigned char textureCount;                     /* 0x28 */
    char pad_29[0x67];
    AglMaterialAnim *anim;                          /* 0x90 */
};

extern void Update__15AglMaterialAnim(AglMaterialAnim *anim);
extern void agxTextureSamplerSet__FiR10AgxTexture(int index, void *sampler);
extern void agxTextureSamplerSetFilter__Fi13AgxFilterModeN21(int index, unsigned short minFilter, unsigned short magFilter, unsigned short mipFilter);
extern void agxTextureSamplerSetWrap__Fi14AgxAddressModeT1(int index, unsigned short wrapS, unsigned short wrapT);
extern void AddRenderState__9AglShaderP11AglMaterial(AglShader *self, AglMaterial *material);

void AddRenderState__11AglMaterialP9AglShader(AglMaterial *self, AglShader *shader)
{
    int i;

    if (self->anim != 0)
        Update__15AglMaterialAnim(self->anim);

    i = self->textureCount;
    while (i--) {
        AglTexture *texture = self->textures[i];

        if (texture != 0) {
            agxTextureSamplerSet__FiR10AgxTexture(i, texture->sampler);
            agxTextureSamplerSetFilter__Fi13AgxFilterModeN21(i, texture->minFilter, texture->magFilter, texture->mipFilter);
            agxTextureSamplerSetWrap__Fi14AgxAddressModeT1(i, texture->wrapS, texture->wrapT);
        }
    }

    shader = shader ? shader : self->source->shaders[0];
    AddRenderState__9AglShaderP11AglMaterial(shader, self);
    shader->vtable->apply((char *)shader + shader->vtable->applyDelta, self);
}
