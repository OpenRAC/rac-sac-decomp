/* Update__19RoboJumpFromChamberf -- 584 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Raises the boss in its chamber, then moves it along an arc to the landing
 * point; the chamber breaks shortly after the jump has started.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct SoundHandle { unsigned int word_00; unsigned int word_04; } SoundHandle;

typedef struct Moby Moby;

typedef struct JumpData {
    float time;                             /* 0x00 */
    unsigned char jumping;                  /* 0x04 */
    unsigned char done;                     /* 0x05 */
    char pad_06[0x2];
    VEC3 start;                             /* 0x08 */
    float startHeight;                      /* 0x14 */
    float breakTime;                        /* 0x18 */
} JumpData;

typedef struct BossParams {
    char pad_00[0x40];
    void *camera;                           /* 0x40 */
    Moby *landing;                          /* 0x44 */
    Moby *chamber;                          /* 0x48 */
} BossParams;

typedef struct FinalBossAnim { int unk_00; } FinalBossAnim;

typedef struct BossState {
    char pad_00[0x58];
    FinalBossAnim anim;                     /* 0x58 */
    char pad_5C[0x9C];
    Moby *shield;                           /* 0xF8 */
} BossState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x18];
    BossParams *params;                     /* 0x54 */
    BossState *state;                       /* 0x58 */
    char pad_5C[0x8];
    int flags;                              /* 0x64 */
};

typedef struct StateContext {
    char pad_00[0xC];
    JumpData *data;                         /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateContext;

typedef struct RoboJumpFromChamber {
    int unk_00;
    StateContext *context;                  /* 0x04 */
} RoboJumpFromChamber;

extern const SoundHandle D_L30_0039A9D0;
extern void PLAYER_SetInvulnerbilityTimer__Ff(float time);
extern void SpecialBreakable_Break__FP4Moby(Moby *moby);
extern void FinalBossAnim_Blend__FP13FinalBossAnimP4MobyUi(FinalBossAnim *anim, Moby *moby, unsigned int id);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);

#define FRAME_TIME (1.0f / 25.0f)

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void AddVec(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void Update__19RoboJumpFromChamberf(RoboJumpFromChamber *self, float dt)
{
    Moby *moby = self->context->moby;
    JumpData *data = self->context->data;
    BossParams *params = moby->params;
    BossState *state = moby->state;

    PLAYER_SetInvulnerbilityTimer__Ff(25.0f);
    if (data->jumping) {
        VEC3 delta;
        VEC3 step;
        VEC3 pos;
        float arc;

        data->breakTime += FRAME_TIME;
        if (data->breakTime < 0.2f) {
            data->breakTime += FRAME_TIME;
            if (data->breakTime >= 0.2f) {
                SpecialBreakable_Break__FP4Moby(params->chamber);
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L30_0039A9D0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            }
        }
        data->time += FRAME_TIME;
        if (data->time > 1.0f) {
            data->time = 1.0f;
            data->done = 1;
        }
        Sub(&delta, &params->landing->pos, &data->start);
        Scale(&step, &delta, data->time);
        AddVec(&pos, &data->start, &step);
        CopyVec3(&moby->pos, &pos);
        arc = data->time * 2.0f - 1.0f;
        moby->pos.y += (-(arc * arc) + 1.0f) * 1.5f;
    } else {
        moby->pos.y += 1.5f * FRAME_TIME;
        if (moby->pos.y - data->startHeight >= 3.0f) {
            moby->pos.y = data->startHeight + 3.0f;
            CopyVec3(&data->start, &moby->pos);
            data->jumping = 1;
            FinalBossAnim_Blend__FP13FinalBossAnimP4MobyUi(&state->anim, moby, 5);
        }
    }
}
