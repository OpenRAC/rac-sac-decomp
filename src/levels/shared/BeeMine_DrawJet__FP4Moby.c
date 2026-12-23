/* BeeMine_DrawJet__FP4Moby -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the jet under a flying mine: starts its fire card the first time, then
 * keeps every card blowing downwards and updates it.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

struct FireCardConfig;

typedef struct FireCard {
    char pad_00[0x18];
    VEC3 velocity;              /* 0x18 */
    char pad_24[8];
    const MATRIX4 *matrix;      /* 0x2C */
    char pad_30[0x20];
} FireCard;

typedef struct BeeMineState {
    char pad_00[0x5C];
    FireCard cards[8];          /* 0x5C */
    char pad_2DC[0x20];
    unsigned char jetStarted;   /* 0x2FC */
} BeeMineState;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    char pad_40[0x18];
    BeeMineState *state;        /* 0x58 */
} Moby;

extern const VEC3 G_UpVector;
extern const unsigned int D_L03_002D6434;
extern const struct FireCardConfig D_L03_002D6408;

extern void FireCard_Start__FP8FireCardPC14FireCardConfigPC7MATRIX4b(FireCard *card, const struct FireCardConfig *config, const MATRIX4 *matrix, int flag);
extern void FireCard_Update__FP8FireCardb(FireCard *card, int first);

static __inline__ void ScaleVec3(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

void BeeMine_DrawJet__FP4Moby(Moby *self)
{
    BeeMineState *state = self->state;
    unsigned int i;

    if (!state->jetStarted) {
        FireCard_Start__FP8FireCardPC14FireCardConfigPC7MATRIX4b(&state->cards[0], &D_L03_002D6408, &self->matrix, 1);
        state->jetStarted = 1;
    } else {
        for (i = 0; i < D_L03_002D6434; i++) {
            FireCard *card = &state->cards[i];

            card->matrix = &self->matrix;
            ScaleVec3(&card->velocity, &G_UpVector, -0.6f);
            FireCard_Update__FP8FireCardb(card, i == 0);
        }
    }
}
