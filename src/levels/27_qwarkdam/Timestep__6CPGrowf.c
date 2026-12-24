/* Timestep__6CPGrowf -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the claimed leak up when the pirate is not busy growing and has moved
 * fifteen units or more away from it.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

struct Moby;

typedef struct LeakParams {
    struct Moby *center;            /* 0x00 */
} LeakParams;

typedef struct Moby {
    VEC4 row[3];                    /* 0x00 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x14];
    LeakParams *params;             /* 0x54 */
} Moby;

typedef struct StateMachine {
    char pad_00[4];
    struct State *active;           /* 0x04 */
    struct State *next;             /* 0x08 */
    void *transient;                /* 0x0C */
    Moby *owner;                    /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
    const void *vtable;             /* 0x08 */
    Moby *leak;                     /* 0x0C */
    int unk_10;                     /* 0x10 */
} State;

extern void DamLeak_ReleaseGrowTarget__FP4Mobyb(Moby *leak, unsigned char grown);

static __inline__ float DistanceSquaredXZ(const VEC4 *a, const VEC4 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

void Timestep__6CPGrowf(State *self, float dt)
{
    if (self->leak != 0 && self->machine->active != self && self->unk_10 != 0) {
        if (DistanceSquaredXZ(&self->leak->params->center->pos, &self->machine->owner->pos) >= 225.0f) {
            DamLeak_ReleaseGrowTarget__FP4Mobyb(self->leak, 0);
            self->leak = 0;
        }
    }
}
