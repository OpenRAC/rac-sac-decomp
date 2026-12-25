/* CanActivate__18CasinoGuard_Patrol -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The guard can patrol when it has a path to follow and its patrol was not
 * interrupted.
 */

typedef struct Navigate {
    char pad_00[0x40];
    void *path;         /* 0x40 */
} Navigate;

typedef struct GuardData {
    char pad_00[0x94];
    unsigned char interrupted; /* 0x94 */
} GuardData;

typedef struct Moby {
    char pad_00[0x54];
    Navigate *nav;      /* 0x54 */
    GuardData *data;    /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;         /* 0x10 */
} StateMachine;

typedef struct CasinoGuard_Patrol {
    char pad_00[4];
    StateMachine *machine; /* 0x04 */
} CasinoGuard_Patrol;

typedef struct Bool8 {
    unsigned char value;
} Bool8;

/* Whether there is a path to walk and the last walk along it was not interrupted. */
static __inline__ Bool8 HasOpenPath(const Navigate *nav, const GuardData *data)
{
    Bool8 r;

    r.value = nav->path != 0 && !data->interrupted;
    return r;
}

int CanActivate__18CasinoGuard_Patrol(CasinoGuard_Patrol *self)
{
    Moby *moby = self->machine->moby;
    Navigate *nav = moby->nav;
    GuardData *data = moby->data;

    return HasOpenPath(nav, data).value;
}
