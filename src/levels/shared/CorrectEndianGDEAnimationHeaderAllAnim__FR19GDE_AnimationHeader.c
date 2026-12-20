/* CorrectEndianGDEAnimationHeaderAllAnim__FR19GDE_AnimationHeader -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Byte-swaps every animation record referenced by an animation header.
 *
 * Adapted from rac5-sm-decomp src/levels/03_kalidon/LEVEL_03_1E2520.c (counted-array loop shape).
 */

struct GDE_Animation;

struct GDE_AnimationHeader {
    struct GDE_Animation *anims;    /* 0x00 */
    unsigned char pad04[4];
    unsigned char count;            /* 0x08 */
};

struct GDE_Animation {
    unsigned char pad00[64];
};

extern void CorrectEndianGDEAnimation__FR13GDE_Animation(struct GDE_Animation *anim);

void CorrectEndianGDEAnimationHeaderAllAnim__FR19GDE_AnimationHeader(struct GDE_AnimationHeader *self)
{
    unsigned int i;

    for (i = 0; i < self->count; i++) {
        CorrectEndianGDEAnimation__FR13GDE_Animation(self->anims + i);
    }
}
