/* PostAnimCallback__18JackState_WalkPathP4Moby -- 464 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * While the player stands in one of the bomb triggers of the path, launches
 * bombs from alternating hands at the configured rate, then pauses.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} __attribute__((aligned(16))) VEC4;

typedef struct MATRIX4 {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
} MATRIX4;

typedef struct BombController {
    char pad_00[0x45];
    unsigned char triggerCount; /* 0x45 */
    char pad_46[0xE];
    struct Trigger **triggers;  /* 0x54 */
} BombController;

typedef struct JackParams {
    char pad_00[0x34];
    BombController *bombs;      /* 0x34 */
    char pad_38[8];
    float bombDelay;            /* 0x40 */
    unsigned int bombCount;     /* 0x44 */
    float bombPause;            /* 0x48 */
} JackParams;

typedef struct JackData {
    char pad_00[0x4C];
    float bombTimer;            /* 0x4C */
} JackData;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    char pad_40[6];
    unsigned char phase;        /* 0x46 */
    char pad_47[0xD];
    JackParams *params;         /* 0x54 */
    JackData *state;            /* 0x58 */
} Moby;

struct JackState_WalkPath;

extern Moby *g_pActivePlayer;
extern const VEC3 G_UpVector;
extern unsigned int D_L10_002AE9E0[2];

extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const struct Trigger *trigger, const void *point);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *matrix, unsigned int bone, int flag, int arg);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern void JackChaseBomb_Launch__FP4MobyPC7TriggerPC4VEC3T2(Moby *moby, const struct Trigger *trigger, const void *pos, const VEC3 *up);

static __inline__ void AddScaled(VEC3 *out, const VEC4 *a, const VEC4 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ struct Trigger **GetTrigger(const BombController *bombs, unsigned int i)
{
    return &bombs->triggers[i];
}

static __inline__ void AdvanceTimer(float *timer, float step)
{
    *timer += step;
}

void PostAnimCallback__18JackState_WalkPathP4Moby(struct JackState_WalkPath *self, Moby *moby)
{
    JackParams *params = moby->params;
    JackData *data = moby->state;
    const VEC4 *playerPos = &g_pActivePlayer->matrix.pos;
    unsigned int count;
    unsigned int i;

    if (params->bombs != 0) {
        count = params->bombs->triggerCount;
        for (i = 0; i < count; i++) {
            const struct Trigger *trigger = *GetTrigger(params->bombs, i);

            if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(trigger, playerPos)) {
                AdvanceTimer(&data->bombTimer, 1.0f / 25.0f);
                if (moby->phase < params->bombCount) {
                    if (data->bombTimer >= params->bombDelay) {
                        MATRIX4 hand;
                        VEC3 smoke;

                        MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &hand, D_L10_002AE9E0[moby->phase & 1], 1, 0);
                        AddScaled(&smoke, &hand.pos, &hand.right, -0.8f);
                        FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(30, &smoke);
                        JackChaseBomb_Launch__FP4MobyPC7TriggerPC4VEC3T2(moby, trigger, &hand.pos, &G_UpVector);
                        moby->phase++;
                        data->bombTimer = 0.0f;
                    }
                } else if (data->bombTimer >= params->bombPause) {
                    moby->phase = 0;
                    data->bombTimer = 0.0f;
                }
                break;
            }
        }
    }
}
