/* CanActivate__21MoveToValidFirePosLOS -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the enemy should move to a firing position: when it already does, it goes
 * on until its timer has run out and the position is valid; otherwise it starts as soon as
 * the position is not valid.
 */

struct Moby;
struct Navigate;

typedef struct { float x, y, z; } VEC3;

typedef struct MoveToValidFirePosLOSConfig {
    float startRange;               /* 0x00 */
    float keepRange;                /* 0x04 */
    float minDot;                   /* 0x08 */
    char pad_0C[4];
    VEC3 offset;                    /* 0x10 */
    char pad_1C[4];
    unsigned char needsScreen;      /* 0x20 */
    unsigned char checkFlag;        /* 0x21 */
} MoveToValidFirePosLOSConfig;

struct MoveToValidFirePosLOS;

typedef struct VMethod {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    int (*func)(struct MoveToValidFirePosLOS *self, float range); /* 0x04 */
} VMethod;

typedef struct StateMachine {
    char pad_00[4];
    struct MoveToValidFirePosLOS *current; /* 0x04 */
    char pad_08[4];
    int *timer;                     /* 0x0C */
    struct Moby *moby;              /* 0x10 */
} StateMachine;

typedef struct MoveToValidFirePosLOS {
    int field_00;
    StateMachine *machine;          /* 0x04 */
    const VMethod *vtbl;            /* 0x08 */
    struct Navigate *navigate;      /* 0x0C */
    const MoveToValidFirePosLOSConfig *config; /* 0x10 */
} MoveToValidFirePosLOS;

static __inline__ int IsPosValid(MoveToValidFirePosLOS *self, float range)
{
    const VMethod *method = &self->vtbl[15];

    return method->func((MoveToValidFirePosLOS *)((char *)self + method->delta), range);
}

unsigned char CanActivate__21MoveToValidFirePosLOS(MoveToValidFirePosLOS *self)
{
    StateMachine *machine = self->machine;

    if (machine->current == self) {
        int active = 0;

        if (*machine->timer > 0 || !IsPosValid(self, self->config->keepRange))
            active = 1;
        return active;
    }
    return IsPosValid(self, self->config->startRange) ^ 1;
}
