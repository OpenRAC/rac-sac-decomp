/* SetBlendAlpha__11ApeInstancef -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Converts a blend alpha from 0..1 to a byte and stores it in bits 41..48 of the
 * 64-bit word at +0xA0.
 */

typedef struct ApeInstance {
    unsigned char pad_00[0xA0];
    unsigned long long flags_0A0;           /* 0xA0 */
} ApeInstance;

void SetBlendAlpha__11ApeInstancef(ApeInstance *self, float alpha)
{
    unsigned long long mask = ~(0xFFULL << 41);

    self->flags_0A0 = (self->flags_0A0 & mask)
                    | ((unsigned long long)((int)(alpha * 255.0f) & 0xFF) << 41);
}
