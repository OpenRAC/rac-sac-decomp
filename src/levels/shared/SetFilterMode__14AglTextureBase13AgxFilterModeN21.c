/* SetFilterMode__14AglTextureBase13AgxFilterModeN21 -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chooses how the texture is smoothed when it is shrunk, enlarged and between its sizes.
 */

typedef struct AglTextureBase {
    char pad_00[0xB8];
    unsigned short minFilter;       /* 0xB8 */
    unsigned short magFilter;       /* 0xBA */
    unsigned short mipFilter;       /* 0xBC */
    unsigned short wrapS;           /* 0xBE */
    unsigned short wrapT;           /* 0xC0 */
    unsigned short wrapR;           /* 0xC2 */
    unsigned short changed;         /* 0xC4 */
} AglTextureBase;

void SetFilterMode__14AglTextureBase13AgxFilterModeN21(AglTextureBase *self, int minFilter,
                                                       int magFilter, int mipFilter)
{
    self->mipFilter = mipFilter;
    self->minFilter = minFilter;
    self->magFilter = magFilter;
    self->changed |= 1;
}
