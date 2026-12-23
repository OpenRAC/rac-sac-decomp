/* HenchbotHS_GetPossibleTargets__FP4MobyP14MobyCollResultUi -- 300 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lists the living gadgetbots inside the henchbot's trigger with their squared
 * distance, up to a limit, and returns how many there are.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct HenchbotHSParams {
    char pad_00[0x10];
    void *trigger;                  /* 0x10 */
} HenchbotHSParams;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x18];
    HenchbotHSParams *params;       /* 0x54 */
    char pad_58[0x28];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    char pad_10[0x2C];
    unsigned int mobyCount;         /* 0x3C */
} MobyType;

typedef struct MobyCollResult {
    Moby *moby;                     /* 0x00 */
    float distanceSq;               /* 0x04 */
} MobyCollResult;

extern MobyType *GadgetBot_GetType__Fv(void);
extern int GadgetBot_IsDead__FP4Moby(Moby *moby);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const VEC3 *point);

static __inline__ float DistanceSq(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

unsigned int HenchbotHS_GetPossibleTargets__FP4MobyP14MobyCollResultUi(Moby *self,
    MobyCollResult *results, unsigned int maxResults)
{
    HenchbotHSParams *params = self->params;
    unsigned int count = 0;
    unsigned int i;

    for (i = 0; i < GadgetBot_GetType__Fv()->mobyCount; i++) {
        Moby *bot = &GadgetBot_GetType__Fv()->mobys[i];

        if (!GadgetBot_IsDead__FP4Moby(bot)
            && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &bot->pos)) {
            results[count].moby = bot;
            results[count].distanceSq = DistanceSq(&bot->pos, &self->pos);
            count++;
            if (count >= maxResults)
                break;
        }
    }
    return count;
}
