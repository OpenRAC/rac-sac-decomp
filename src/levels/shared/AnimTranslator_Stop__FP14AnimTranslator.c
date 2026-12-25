/* AnimTranslator_Stop__FP14AnimTranslator -- 16 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the translator and clears its counters.
 */

typedef struct AnimTranslator {
    char pad_00[0x3C];
    int unk_3C;                     /* 0x3C */
    int unk_40;                     /* 0x40 */
    unsigned char unk_44;           /* 0x44 */
    unsigned char unk_45;           /* 0x45 */
    char pad_46[0x1A];
    unsigned char active;           /* 0x60 */
} AnimTranslator;

void AnimTranslator_Stop__FP14AnimTranslator(AnimTranslator *self)
{
    self->active = 0;
    self->unk_3C = 0;
    self->unk_40 = 0;
}
