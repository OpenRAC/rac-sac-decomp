/* ArenaSteamyAcid_Init__FP4Moby -- 240 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Puts the acid on the floor below its spawn point, which stays the start of the stream,
 * and sets its timers, its scrolling offsets and a random colour.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct SteamyAcidState {
    int pourTime;                   /* 0x00 */
    int lifeTime;                   /* 0x04 */
    int splashTime;                 /* 0x08 */
    int delay;                      /* 0x0C */
    VEC3 pos;                       /* 0x10 */
    float scroll[3];                /* 0x1C */
    int unk_28;                     /* 0x28 */
    int unk_2C;                     /* 0x2C */
    int colorConfig;                /* 0x30 */
    float unk_34;                   /* 0x34 */
    unsigned int sound;             /* 0x38 */
} SteamyAcidState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x7];
    unsigned char color;            /* 0x47 */
    char pad_48[0x10];
    SteamyAcidState *state;         /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x8];
    float lifeTime;                 /* 0x70 */
    char pad_74[0xC];
} Moby;

extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);
extern int rand(void);

static __inline__ void Copy(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ int Random(int count)
{
    return rand() % count;
}

int ArenaSteamyAcid_Init__FP4Moby(Moby *self)
{
    SteamyAcidState *state = self->state;

    Copy(&state->pos, &self->matrix.pos);
    GU_ClampToFloor__FP4VEC3fPfb(&self->matrix.pos, 200.0f, 0, 1);
    state->splashTime = 45;
    state->pourTime = 83;
    state->lifeTime = 1345;
    state->delay = 212;
    state->scroll[0] = 0.0f;
    state->scroll[1] = 0.2f;
    state->scroll[2] = 0.3f;
    state->unk_28 = 0;
    state->unk_2C = 0;
    state->colorConfig = Random(3);
    state->unk_34 = 1.0f;
    self->flags |= 0x20;
    return 1;
}
