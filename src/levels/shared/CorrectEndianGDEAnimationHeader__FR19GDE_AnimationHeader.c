/* CorrectEndianGDEAnimationHeader__FR19GDE_AnimationHeader -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Byte-swaps the animation list and the word after it in an animation header.
 *
 * Adapted from rac-sac-decomp src/levels/shared/CorrectEndianFlyingCarSpawnerPvars__FR21FlyingCarSpawnerPvars.c.
 */

struct GDE_Animation;

typedef struct GDE_AnimationHeader {
    struct GDE_Animation *anims;  /* 0x00 */
    unsigned int unk_04;          /* 0x04 */
    unsigned char count;          /* 0x08 */
} GDE_AnimationHeader;

extern void ApeEndianSwap__H1Z13GDE_Animation_RPX01_v(struct GDE_Animation **anims);

typedef union EndianWord {
    unsigned int word;
    struct {
        unsigned int b0 : 8;
        unsigned int b1 : 8;
        unsigned int b2 : 8;
        unsigned int b3 : 8;
    } bytes;
} EndianWord;

static __inline__ void EndianSwap(void *value)
{
    const unsigned char *in = value;
    unsigned int first = in[0];
    unsigned int second = in[1];
    unsigned int third = in[2];
    unsigned int fourth = in[3];
    EndianWord out;

    out.bytes.b3 = first;
    out.bytes.b2 = second;
    out.bytes.b1 = third;
    out.bytes.b0 = fourth;
    *(unsigned int *)value = out.word;
}

void CorrectEndianGDEAnimationHeader__FR19GDE_AnimationHeader(GDE_AnimationHeader *self)
{
    ApeEndianSwap__H1Z13GDE_Animation_RPX01_v(&self->anims);
    EndianSwap(&self->unk_04);
}
