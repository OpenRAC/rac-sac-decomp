/* SetWrapMode__10AglTexture14AgxAddressModeN21 -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the three texture addressing modes, both in the stored sampler state and in
 * the clamp bits of the graphics texture.
 */

typedef struct AglTexture {
    char pad_00[0x38];
    unsigned long long wrapBitsS : 2;   /* 0x38 */
    unsigned long long wrapBitsT : 2;
    unsigned long long unk_38 : 60;
    char pad_40[0x7E];
    unsigned short wrapS;               /* 0xBE */
    unsigned short wrapT;               /* 0xC0 */
    unsigned short wrapR;               /* 0xC2 */
    unsigned short changed;             /* 0xC4 */
} AglTexture;

void SetWrapMode__10AglTexture14AgxAddressModeN21(AglTexture *self, int wrapS, int wrapT, int wrapR)
{
    self->wrapR = wrapR;
    self->wrapS = wrapS;
    self->wrapT = wrapT;
    self->wrapBitsS = wrapS;
    self->wrapBitsT = wrapT;
    self->changed |= 2;
}
