/* HenchbotA_GetPossibleTargets__FP4MobyP14MobyCollResultUi -- 316 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Collects the living gadget bots inside the henchbot's trigger, each with its
 * squared distance, up to the given number, and returns how many were found.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct HenchbotParams {
    char pad_00[0x3C];
    const void *trigger;                    /* 0x3C */
} HenchbotParams;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x18];
    HenchbotParams *params;                 /* 0x54 */
    char pad_58[0xC];
    unsigned char flags;                    /* 0x64 */
    char pad_65[0x1B];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                            /* 0x0C */
    char pad_10[0x2C];
    unsigned int count;                     /* 0x3C */
} MobyType;

typedef struct MobyCollResult {
    Moby *moby;                             /* 0x00 */
    float distance;                         /* 0x04 */
} MobyCollResult;

extern MobyType *GadgetBot_GetType__Fv(void);
extern int GadgetBot_IsDead__FP4Moby(Moby *moby);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const VEC3 *point);

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

unsigned int HenchbotA_GetPossibleTargets__FP4MobyP14MobyCollResultUi(Moby *moby, MobyCollResult *results, unsigned int max)
{
    unsigned int found = 0;
    HenchbotParams *params = moby->params;
    unsigned int i;

    for (i = 0; i < GadgetBot_GetType__Fv()->count; i++) {
        Moby *bot = &GadgetBot_GetType__Fv()->mobys[i];

        if ((bot->flags & 1) && !GadgetBot_IsDead__FP4Moby(bot) && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &bot->pos)) {
            MobyCollResult *result = &results[found];

            result->moby = bot;
            result->distance = DistanceSquared(&bot->pos, &moby->pos);
            found++;
            if (found >= max) {
                break;
            }
        }
    }
    return found;
}
