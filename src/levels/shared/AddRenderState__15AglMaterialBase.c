/* AddRenderState__15AglMaterialBase -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the material's animation, then pushes each texture's sampler
 * state (filter and wrap modes) to the graphics layer, last texture first.
 */

typedef struct AglTexture AglTexture;
typedef struct AglMaterialAnim AglMaterialAnim;

typedef struct AglMaterialBase {
    char pad_00[0x14];
    AglTexture *texture[5];        /* 0x14..0x27 */
    unsigned char numTexture;      /* 0x28 */
    char pad_29[0x90 - 0x29];
    AglMaterialAnim *anim;         /* 0x90 */
} AglMaterialBase;

extern void Update__15AglMaterialAnim(AglMaterialAnim *anim);
extern void agxTextureSamplerSet__FiR10AgxTexture(int index, void *sampler);
extern void agxTextureSamplerSetFilter__Fi13AgxFilterModeN21(int index, unsigned short minFilter,
                                                           unsigned short magFilter,
                                                           unsigned short mipFilter);
extern void agxTextureSamplerSetWrap__Fi14AgxAddressModeT1(int index, unsigned short wrapS,
                                                          unsigned short wrapT);

void AddRenderState__15AglMaterialBase(AglMaterialBase *self)
{
    int i;
    AglTexture *tex;

    if (self->anim != 0) {
        Update__15AglMaterialAnim(self->anim);
    }

    i = self->numTexture;
    i = i - 1;
    while (i != -1) {
        tex = self->texture[i];
        if (tex != 0) {
            agxTextureSamplerSet__FiR10AgxTexture(i, (char *)tex + 0x38);
            agxTextureSamplerSetFilter__Fi13AgxFilterModeN21(i, *(unsigned short *)((char *)tex + 0xB8),
                                                           *(unsigned short *)((char *)tex + 0xBA),
                                                           *(unsigned short *)((char *)tex + 0xBC));
            agxTextureSamplerSetWrap__Fi14AgxAddressModeT1(i, *(unsigned short *)((char *)tex + 0xBE),
                                                          *(unsigned short *)((char *)tex + 0xC0));
        }
        i--;
    }
}
