/* Elevator_DoMatchHero__FP4Moby -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the elevator, at rest at one end of its path, should go to the
 * end where the player waits.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct ElevatorParams {
    void *path;                             /* 0x00 */
    const struct Trigger *endTrigger;       /* 0x04 */
    const struct Trigger *startTrigger;     /* 0x08 */
    char pad_0C[2];
    unsigned char matchHero;                /* 0x0E */
} ElevatorParams;

typedef struct Moby {
    char pad_00[0x54];
    ElevatorParams *params;                 /* 0x54 */
    char pad_58[0x18];
    float progress;                         /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const struct Trigger *trigger, const VEC3 *point);

static __inline__ int IsNearly(float a, float b)
{
    return __builtin_fabsf(a - b) <= 0.00001f;
}

int Elevator_DoMatchHero__FP4Moby(Moby *moby)
{
    ElevatorParams *params = moby->params;

    if (params->matchHero) {
        if ((unsigned char)IsNearly(moby->progress, 0.0f)) {
            if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->startTrigger, &g_pActivePlayer->pos))
                return 1;
        } else if ((unsigned char)IsNearly(moby->progress, 1.0f)) {
            if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->endTrigger, &g_pActivePlayer->pos))
                return 1;
        }
    }
    return 0;
}
