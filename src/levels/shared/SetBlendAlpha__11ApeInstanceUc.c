/* SetBlendAlpha__11ApeInstanceUc -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the 8-bit blend alpha in bits 41..48 of the 64-bit word at +0xA0.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_01_03C0E8.c.
 */

typedef struct ApeInstanceBlend {
    unsigned char pad_00[0xA0];
    unsigned long long word;    /* 0xA0 */
} ApeInstanceBlend;

void SetBlendAlpha__11ApeInstanceUc(ApeInstanceBlend *self, unsigned char alpha)
{
    unsigned long long mask = ~(0xFFULL << 41);

    self->word = (self->word & mask) | (((unsigned long long)(alpha & 0xFF)) << 41);
}
