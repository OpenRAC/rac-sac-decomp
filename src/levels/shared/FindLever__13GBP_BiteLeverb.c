/* FindLever__13GBP_BiteLeverb -- 528 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the nearest lever in reach that the bot stands behind and that is
 * free, claiming it for the bot when asked to.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Controller Controller;
typedef struct Moby Moby;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;            /* 0x30 */
} MobyType;

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed;                /* 0x10 */
} MobyAnim;

struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    MobyType *type;             /* 0x40 */
    char pad_44[0x48 - 0x44];
    MobyAnim *anim;             /* 0x48 */
    char pad_4C[0x58 - 0x4C];
    Controller *controller;     /* 0x58 */
};

typedef struct BiteLeverData {
    VEC3 startForward;          /* 0x00 */
    VEC3 startPos;              /* 0x0C */
    float time;                 /* 0x18 */
    int phase;                  /* 0x1C */
    Moby *lever;                /* 0x20 */
} BiteLeverData;

typedef struct StateMachine {
    char pad_00[0x0C];
    BiteLeverData *data;             /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct GBP_BiteLever {
    char pad_00[0x04];
    StateMachine *machine;      /* 0x04 */
} GBP_BiteLever;

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct MobyCollResult {
    Moby *moby;                 /* 0x00 */
    float distance;             /* 0x04 */
} MobyCollResult;

extern void *memset(void *dst, int value, unsigned int size);
extern float sqrtf(float x);
extern int MOBYCOLL_FindMobysInSphereSorted__FP14MobyCollResultiPC4VEC3fiii25MobyFormCollisionCategory(
    MobyCollResult *results, int max, const VEC4 *center, float radius, int a, int b, int c, int category);
extern void GetBiteLeverPos__13GBP_BiteLeverP4VEC3P4Moby(GBP_BiteLever *self, VEC3 *out, Moby *lever);
extern int GadgetBotLever_Claim__FP4MobyT0(Moby *lever, Moby *claimer);
extern int GadgetBotLever_QueryClaim__FP4MobyT0(Moby *lever, Moby *claimer);

static __inline__ float DistanceSquaredXZ(const VEC4 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

static __inline__ void SetDirectionXZ(VEC2 *out, const VEC4 *to, const VEC4 *from)
{
    out->x = to->x - from->x;
    out->y = to->z - from->z;
}

static __inline__ void SetLength2(VEC2 *v, float newLength)
{
    float scale = v->x * v->x + v->y * v->y;

    if (!(scale < 9.5367431640625e-07f)) {
        scale = sqrtf(scale);
        scale = newLength / scale;
        v->x = scale * v->x;
        v->y = scale * v->y;
    }
}

Moby *FindLever__13GBP_BiteLeverb(GBP_BiteLever *self, int claim)
{
    Moby *moby = self->machine->moby;
    MobyCollResult results[8];
    int count;
    int i;

    memset(results, 0, sizeof(results));
    count = MOBYCOLL_FindMobysInSphereSorted__FP14MobyCollResultiPC4VEC3fiii25MobyFormCollisionCategory(
        results, 8, &moby->pos, 1.0f, 0x29, 1, 0x10, 0);
    for (i = 0; i < count; i++) {
        Moby *lever = results[i].moby;

        if (lever->type->id == 0x11987E99) {
            VEC3 pos;

            GetBiteLeverPos__13GBP_BiteLeverP4VEC3P4Moby(self, &pos, lever);
            if (!(DistanceSquaredXZ(&moby->pos, &pos) > 3.0625f)) {
                VEC2 dir;
                int free;

                SetDirectionXZ(&dir, &moby->pos, &lever->pos);
                SetLength2(&dir, 1.0f);
                if (dir.x * lever->forward.x + dir.y * lever->forward.z <= 0.0f) {
                    if (claim) {
                        free = GadgetBotLever_Claim__FP4MobyT0(lever, moby);
                    } else {
                        free = GadgetBotLever_QueryClaim__FP4MobyT0(lever, moby);
                    }
                    if (free) {
                        return lever;
                    }
                }
            }
        }
    }
    return 0;
}
