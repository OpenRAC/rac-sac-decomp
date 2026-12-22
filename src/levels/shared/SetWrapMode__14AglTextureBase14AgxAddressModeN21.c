/* SetWrapMode__14AglTextureBase14AgxAddressModeN21 -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chooses what the texture does past its edges in each direction.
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

void SetWrapMode__14AglTextureBase14AgxAddressModeN21(AglTextureBase *self, int wrapS, int wrapT,
                                                      int wrapR)
{
    self->wrapR = wrapR;
    self->wrapS = wrapS;
    self->wrapT = wrapT;
    self->changed |= 2;
}
