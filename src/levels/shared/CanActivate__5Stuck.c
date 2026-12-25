/* CanActivate__5Stuck -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the stuck state active while the target is out of reach and has not moved
 * away from the point remembered at the start. The result of Navigate_MakeValidPos is
 * not used, only the flag it writes.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct StateMachine {
    char pad_00[0x4];
    struct Stuck *activeState;          /* 0x04 */
    char pad_08[0x4];
    VEC2 *memory;                       /* 0x0C */
    struct Moby *moby;                  /* 0x10 */
} StateMachine;

typedef struct StuckConfig {
    unsigned int anim;                  /* 0x00 */
    float distance;                     /* 0x04 */
} StuckConfig;

typedef struct Stuck {
    int field_00;                       /* 0x00 */
    StateMachine *machine;              /* 0x04 */
    int field_08;                       /* 0x08 */
    struct Navigate *navigate;          /* 0x0C */
    const StuckConfig *config;          /* 0x10 */
} Stuck;

extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int target, void *pos);
extern int Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(const struct Navigate *navigate, VEC4 *pos, unsigned char *moved, unsigned int flags);

static __inline__ unsigned char IsWithin(const VEC4 *a, const VEC2 *b, float distance)
{
    float dx = a->x - b->x;
    float dy = a->z - b->y;

    return dx * dx + dy * dy <= distance * distance;
}

/* Puts a position back into the walkable area; tells whether it had to move. */
static __inline__ unsigned char MakeValid(const struct Navigate *navigate, VEC4 *pos)
{
    unsigned char moved;

    Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(navigate, pos, &moved, 1);
    return moved;
}

int CanActivate__5Stuck(Stuck *self)
{
    VEC4 target;

    if (self->machine->activeState != self) {
        return 0;
    }
    ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &target);
    target.w = 1.0f;
    if (!MakeValid(self->navigate, &target)) {
        return 0;
    }
    return IsWithin(&target, self->machine->memory, self->config->distance);
}
