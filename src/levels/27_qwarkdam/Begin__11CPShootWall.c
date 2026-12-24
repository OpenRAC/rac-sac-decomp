/* Begin__11CPShootWall -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the leak to shoot at. When the pirate cannot shoot from where it stands,
 * it is sent to a random valid point of the leak's trigger.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct Navigate Navigate;
typedef struct Trigger Trigger;

typedef struct LeakParams {
    char pad_00[8];
    const Trigger *shootTrigger;    /* 0x08 */
} LeakParams;

typedef struct Moby {
    VEC4 row[3];                    /* 0x00 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x14];
    void *params;                   /* 0x54 */
} Moby;

/* What the behaviour remembers while it is active. */
typedef struct ShootWallData {
    Moby *leak;                     /* 0x00 */
    unsigned char inPlace;          /* 0x04 */
} ShootWallData;

typedef struct StateMachine {
    char pad_00[0xC];
    ShootWallData *transient;       /* 0x0C */
    Moby *owner;                    /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
} State;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b,
    float start);
extern Moby *CactusPirate_GetShootPos__FP4Moby(Moby *moby);
extern int IsValidShootPos__11CPShootWallPC4VEC3(State *self, const VEC3 *pos);
extern void TRIGGER_GetRandomPoint__FPC7TriggerP4VEC4(const Trigger *trigger, VEC4 *out);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);

void Begin__11CPShootWall(State *self)
{
    Moby *moby = self->machine->owner;
    ShootWallData *data = self->machine->transient;
    Navigate *navigate = moby->params;

    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 6, 0.125f, 0, 1, 0.0f);
    data->leak = CactusPirate_GetShootPos__FP4Moby(moby);
    if (IsValidShootPos__11CPShootWallPC4VEC3(self, (const VEC3 *)&moby->pos)) {
        data->inPlace = 1;
    } else {
        VEC4 point;

        do {
            TRIGGER_GetRandomPoint__FPC7TriggerP4VEC4(((LeakParams *)data->leak->params)->shootTrigger, &point);
            point.y = 5.0f;
        } while (!IsValidShootPos__11CPShootWallPC4VEC3(self, (const VEC3 *)&point));
        Navigate_SetTargetPos__FP8NavigatePC4VEC3b(navigate, (const VEC3 *)&point, 1);
        data->inPlace = 0;
    }
}
