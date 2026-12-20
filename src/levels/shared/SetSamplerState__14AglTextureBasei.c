/* SetSamplerState__14AglTextureBasei -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pushes the texture object and its filter and wrap settings to the
 * hardware sampler slot given by the index.
 */

extern void agxTextureSamplerSet__FiR10AgxTexture(int index, void *tex);
extern void agxTextureSamplerSetFilter__Fi13AgxFilterModeN21(int index, unsigned short minF, unsigned short magF, unsigned short mipF);
extern void agxTextureSamplerSetWrap__Fi14AgxAddressModeT1(int index, unsigned short u, unsigned short v);

struct AglTextureBase {
    char pad_00[0x38];
    char m_agxTexture[0xB8 - 0x38];   /* 0x38 */
    unsigned short m_filterMin;       /* 0xB8 */
    unsigned short m_filterMag;       /* 0xBA */
    unsigned short m_filterMip;       /* 0xBC */
    unsigned short m_wrapU;           /* 0xBE */
    unsigned short m_wrapV;           /* 0xC0 */
};

void SetSamplerState__14AglTextureBasei(struct AglTextureBase *self, int index)
{
    agxTextureSamplerSet__FiR10AgxTexture(index, self->m_agxTexture);
    agxTextureSamplerSetFilter__Fi13AgxFilterModeN21(index, self->m_filterMin, self->m_filterMag, self->m_filterMip);
    agxTextureSamplerSetWrap__Fi14AgxAddressModeT1(index, self->m_wrapU, self->m_wrapV);
}
