/* CanActivate__6CPGrow -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the pirate may grow on its leak: the leak must still be meant for
 * this pirate, else it is given up, and when the check is on, the target must be
 * within 8 units, measured horizontally.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x9];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x12];
    struct PirateVars *vars;     /* 0x58 */
} Moby;

typedef struct PirateVars {
    char pad_00[0x110];
    unsigned int target;        /* 0x110 */
} PirateVars;

typedef struct StateMachine {
    struct State *first;        /* 0x00 */
    struct State *current;      /* 0x04 */
    struct State *previous;     /* 0x08 */
    void *data;                 /* 0x0C */
    struct Moby *moby;          /* 0x10 */
} StateMachine;

typedef struct CPGrow {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
    int unk_08;
    Moby *leak;                 /* 0x0C */
    int checkTarget;            /* 0x10 */
} CPGrow;

extern Moby *DamLeak_GetGrowTarget__FP4Moby(Moby *leak);
extern VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int target);

static __inline__ float DistSqXZ(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

static __inline__ int IsGrowTarget(Moby *leak, const Moby *moby)
{
    return DamLeak_GetGrowTarget__FP4Moby(leak) == moby;
}

int CanActivate__6CPGrow(CPGrow *self)
{
    Moby *moby = self->machine->moby;
    PirateVars *vars = moby->vars;

    if (moby->mode == 0 && self->leak != 0) {
        int inRange;

        if (!IsGrowTarget(self->leak, moby)) {
            self->leak = 0;
            return 0;
        }
        inRange = 0;
        if (self->checkTarget == 0 || DistSqXZ(ENEMYTARGET_GetTargetPos__FUi(vars->target), &moby->pos) <= 64.0f) {
            inRange = 1;
        }
        return inRange;
    }
    return 0;
}
