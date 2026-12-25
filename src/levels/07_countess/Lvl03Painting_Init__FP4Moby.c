/* Lvl03Painting_Init__FP4Moby -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the two objects linked to the painting and sets up its state:
 * a random value between three and five, and a cleared byte.
 */

typedef struct Moby Moby;

typedef struct MobyLink {
    Moby *moby;
} MobyLink;

typedef struct PaintingParams {
    MobyLink link_00;
    MobyLink saw; /* 0x04 */
} PaintingParams;

typedef struct PaintingState {
    float unk_00;         /* 0x00 */
    char pad_04[4];
    unsigned char unk_08; /* 0x08 */
} PaintingState;

struct Moby {
    char pad_00[0x54];
    PaintingParams *params; /* 0x54 */
    PaintingState *state;   /* 0x58 */
};

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int allow_missing);
extern int rand(void);

static __inline__ float RandomRange(float min, float max)
{
    return min + (float)rand() * (1.0f / 2147483648.0f) * (max - min);
}

int Lvl03Painting_Init__FP4Moby(Moby *self)
{
    PaintingParams *params = self->params;
    PaintingState *state = self->state;

    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_00, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->saw, 0);
    state->unk_08 = 0;
    state->unk_00 = RandomRange(3.0f, 5.0f);
    return 1;
}
