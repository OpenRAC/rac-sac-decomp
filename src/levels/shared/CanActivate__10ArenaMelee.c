/* CanActivate__10ArenaMelee -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the target is close enough and in front of the enemy. The attack only
 * starts once the number of refused opportunities has run out.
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

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ArenaMeleeConfig {
    char pad_00[0x2C];
    float range;                    /* 0x2C */
    float minFacing;                /* 0x30 */
} ArenaMeleeConfig;

typedef struct ArenaMelee {
    int field_00;                   /* 0x00 */
    StateMachine *machine;          /* 0x04 */
    char pad_08[0x8];
    const ArenaMeleeConfig *config; /* 0x10 */
    int field_14;                   /* 0x14 */
    unsigned int skips;             /* 0x18 */
} ArenaMelee;

extern float ENEMYTARGET_GetTargetDir2D__FUiPC4VEC3P4VEC2(unsigned int index, const VEC3 *from, VEC2 *dir);

static __inline__ int IsTargetInReach(const ArenaMelee *self)
{
    const Moby *moby = self->machine->moby;
    VEC2 dir;
    float distance = ENEMYTARGET_GetTargetDir2D__FUiPC4VEC3P4VEC2(0, (const VEC3 *)&moby->pos, &dir);

    return distance <= self->config->range
        && moby->forward.x * dir.x + moby->forward.z * dir.y >= self->config->minFacing;
}

int CanActivate__10ArenaMelee(ArenaMelee *self)
{
    if (IsTargetInReach(self)) {
        if (self->skips == 0)
            return 1;
        self->skips--;
    }
    return 0;
}
