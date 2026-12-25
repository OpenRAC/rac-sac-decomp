/* CanActivate__16ConditionalMelee -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns whether the attack may start: its delay is over and the target is in range
 * and in front of the enemy.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    MobyType *type;                 /* 0x40 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ConditionalMeleeConfig {
    unsigned int anim;              /* 0x00 */
    float hitStart;                 /* 0x04 */
    float hitEnd;                   /* 0x08 */
    float delay;                    /* 0x0C */
    float hitForward;               /* 0x10 */
    float hitUp;                    /* 0x14 */
    float hitRadius;                /* 0x18 */
    float range;                    /* 0x1C */
    float minCos;                   /* 0x20 */
    unsigned int attack;            /* 0x24 */
} ConditionalMeleeConfig;

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

typedef struct ConditionalMelee {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
    char pad_08[4];
    float timer;                    /* 0x0C */
    ConditionalMeleeConfig *config; /* 0x10 */
} ConditionalMelee;

extern float ENEMYTARGET_GetTargetDir2D__FUiPC4VEC3P4VEC2(unsigned int index, const VEC4 *pos, VEC2 *dir);

int CanActivate__16ConditionalMelee(ConditionalMelee *self)
{
    Moby *moby;
    VEC2 dir;
    float distance;

    if (self->timer > 0.0f)
        return 0;
    moby = self->machine->moby;
    distance = ENEMYTARGET_GetTargetDir2D__FUiPC4VEC3P4VEC2(0, &moby->pos, &dir);
    return distance <= self->config->range
        && moby->forward.x * dir.x + moby->forward.z * dir.y >= self->config->minCos;
}
