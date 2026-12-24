/* HighStakesCard_DealCard__FP4MobyP4VEC3 -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Deals a card: remembers where it goes, plays the dealing sound and starts it
 * spinning in from its present orientation.
 */

typedef struct VEC3 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
} VEC3;

typedef struct MATRIX3 {
    VEC3 row[3];                            /* 0x00 */
} MATRIX3;

typedef struct MATRIX4 {
    float m[4][4];                          /* 0x00 */
} MATRIX4;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;                   /* 0x00 */
    unsigned int word_04;                   /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct HighStakesCardState {
    char pad_00[0xC];
    VEC3 target;                            /* 0x0C */
    char pad_18[0x6C];
    MATRIX3 basis;                          /* 0x84 */
    float angle;                            /* 0xA8 */
} HighStakesCardState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[9];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0x12];
    HighStakesCardState *state;             /* 0x58 */
} Moby;

extern SOUND_ASSET_HANDLE D_L15_00397798;
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *sound, const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);
extern void VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(MATRIX3 *dst, const MATRIX4 *src);

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void HighStakesCard_DealCard__FP4MobyP4VEC3(Moby *self, const VEC3 *target)
{
    HighStakesCardState *state = self->state;

    CopyVector(&state->target, target);
    self->mode = 1;
    SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L15_00397798, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(&state->basis, (const MATRIX4 *)self);
    state->angle = 0.0f;
}
