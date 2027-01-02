/* Update__15JumpFromChamberf -- 604 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Raises the boss inside the chamber, then moves him along an arc to his suit
 * and breaks the chamber on the way out.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct SOUND_ASSET_HANDLE SOUND_ASSET_HANDLE;
typedef struct Moby Moby;

typedef struct FightParams {
    char pad_00[0x44];
    Moby *landing;              /* 0x44 */
    Moby *chamber;              /* 0x48 */
} FightParams;

typedef struct FightState {
    char pad_00[0x58];
    int anim;                   /* 0x58 */
} FightState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x18];
    FightParams *params;        /* 0x54 */
    FightState *state;          /* 0x58 */
};

typedef struct JumpData {
    float progress;             /* 0x00 */
    unsigned char jumping;      /* 0x04 */
    unsigned char done;         /* 0x05 */
    char pad_06[2];
    VEC3 start;                 /* 0x08 */
    float startHeight;          /* 0x14 */
    float timer;                /* 0x18 */
} JumpData;

typedef struct StateContext {
    char pad_00[0xC];
    JumpData *data;             /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateContext;

typedef struct JumpFromChamber {
    void *vtable;               /* 0x00 */
    StateContext *context;      /* 0x04 */
} JumpFromChamber;

#define FRAME_TIME (1.0f / 25.0f)
#define BREAK_TIME 0.175f

extern SOUND_ASSET_HANDLE D_L30_0039A9D0;

extern void PLAYER_SetInvulnerbilityTimer__Ff(float time);
extern void SpecialBreakable_Break__FP4Moby(Moby *moby);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SOUND_ASSET_HANDLE *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

void Update__15JumpFromChamberf(JumpFromChamber *self, float dt)
{
    Moby *moby = self->context->moby;
    JumpData *data = self->context->data;
    FightParams *params = moby->params;

    PLAYER_SetInvulnerbilityTimer__Ff(25.0f);

    if (data->jumping) {
        VEC3 delta;
        VEC3 step;
        VEC3 position;
        float arc;

        if (data->timer < BREAK_TIME) {
            data->timer += FRAME_TIME;
            if (data->timer >= BREAK_TIME) {
                SpecialBreakable_Break__FP4Moby(params->chamber);
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L30_0039A9D0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            }
        }

        data->progress += FRAME_TIME;
        if (data->progress > 1.0f) {
            data->progress = 1.0f;
            data->done = 1;
        }

        Subtract(&delta, &params->landing->pos, &data->start);
        Scale(&step, &delta, data->progress);
        Add(&position, &data->start, &step);
        Copy(&moby->pos, &position);

        arc = data->progress * 2.0f - 1.0f;
        moby->pos.y += (-(arc * arc) + 1.0f) * 1.5f;
    } else {
        moby->pos.y += 1.5f * FRAME_TIME;
        if (moby->pos.y - data->startHeight >= 3.0f) {
            moby->pos.y = data->startHeight + 3.0f;
            Copy(&data->start, &moby->pos);
            data->jumping = 1;
            moby->state->anim = 4;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 4, 0.125f, 0, 1, 0.0f);
        }
    }
}
