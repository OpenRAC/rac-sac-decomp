/* GetWanderPos__14BasicNavWanderP4VEC2 -- 508 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks a random point on a ring around the moby, keeps it inside the wander
 * trigger, outside the trigger collection of the navigation and on valid ground,
 * and makes it the navigation target. The point passed in is copied first, but
 * both of its coordinates are overwritten by the random ones before any use.
 * The results of the two clamp calls, of the validity call and of the call that
 * sets the target are not used.
 */

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                /* 0x30 */
} Moby;

struct Trigger;

typedef struct Navigate {
    VEC2 target;                       /* 0x00 */
    char pad_08[0x10];
    const Moby *avoid;                 /* 0x18 */
} Navigate;

struct NavigateParams;

typedef struct BasicNavWanderConfig {
    int walkAnim;                            /* 0x00 */
    int waitAnim;                            /* 0x04 */
    int altWaitAnim;                         /* 0x08 */
    const struct NavigateParams *navParams;  /* 0x0C */
    unsigned int minRadius;                  /* 0x10 */
    unsigned int maxRadius;                  /* 0x14 */
    float minWait;                           /* 0x18 */
    float maxWait;                           /* 0x1C */
} BasicNavWanderConfig;

typedef struct BasicNavWanderData {
    float waitTime;          /* 0x00 */
} BasicNavWanderData;

typedef struct StateMachine {
    char pad_00[0xC];
    BasicNavWanderData *data;                /* 0x0C */
    struct Moby *moby;       /* 0x10 */
} StateMachine;

typedef struct BasicNavWander {
    int unk_00;
    StateMachine *machine;               /* 0x04 */
    const void *vtable;                  /* 0x08 */
    const BasicNavWanderConfig *config;  /* 0x0C */
    struct Navigate *nav;                /* 0x10 */
    const struct Trigger *trigger;       /* 0x14 */
} BasicNavWander;

extern void *memset(void *dst, int value, unsigned int size);
extern float sqrtf(float x);
extern int TRIGGER_ClampPointInside__FPC7TriggerP4VEC3(const struct Trigger *trigger, VEC4 *point);
extern int TriggerCollection_ClampPointOutsideXZ__FPC4MobyP4VEC4(const Moby *collection, VEC4 *point);
extern int Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(const Navigate *nav, VEC4 *pos, unsigned char *moved, unsigned int flags);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *nav, const VEC4 *pos, int now);
extern int rand(void);

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + range * (rand() * (1.0f / 2147483648.0f));
}

void GetWanderPos__14BasicNavWanderP4VEC2(BasicNavWander *self, VEC2 *out)
{
    VEC4 pos;
    float radius;
    float width;
    const Moby *moby;

    memset(&pos, 0, sizeof(pos));
    pos.x = out->x;
    pos.z = out->y;
    radius = RandomRange(self->config->minRadius, self->config->maxRadius);
    pos.z = RandomRange(-radius, radius);
    width = sqrtf(radius * radius - pos.z * pos.z);
    pos.x = RandomRange(-width, width);
    moby = self->machine->moby;
    pos.x += moby->pos.x;
    pos.z += moby->pos.z;
    TRIGGER_ClampPointInside__FPC7TriggerP4VEC3(self->trigger, &pos);
    if (self->nav->avoid != 0)
        TriggerCollection_ClampPointOutsideXZ__FPC4MobyP4VEC4(self->nav->avoid, &pos);
    Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(self->nav, &pos, 0, 0);
    out->x = pos.x;
    out->y = pos.z;
    Navigate_SetTargetPos__FP8NavigatePC4VEC3b(self->nav, &pos, 0);
}
