/* CalculateNextAttack__19ArenaMeleeEtiquette -- 552 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the next attack at random among those that can start at the target's distance.
 * Every attack has a weight, and another one for when it was also the last attack.
 * An attack that cannot start and one that is out of range both get the weight zero, each in its own branch.
 * The w component of the copied target position is set and never read.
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

typedef struct VirtualSlot {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    int (*call)(void *self);        /* 0x04 */
} VirtualSlot;

typedef struct ArenaBehaviorVtbl {
    VirtualSlot slot_00[2];         /* 0x00 */
    VirtualSlot canActivate;        /* 0x10 */
} ArenaBehaviorVtbl;

typedef struct ArenaBehavior {
    int field_00;                   /* 0x00 */
    int field_04;                   /* 0x04 */
    const ArenaBehaviorVtbl *vtbl;  /* 0x08 */
} ArenaBehavior;

typedef struct MEAttackConfig {
    float minDistance;              /* 0x00 */
    float maxDistance;              /* 0x04 */
    float weight;                   /* 0x08 */
    float repeatWeight;             /* 0x0C */
} MEAttackConfig;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ArenaMeleeEtiquette {
    int field_00;                   /* 0x00 */
    StateMachine *machine;          /* 0x04 */
    char pad_08[0x10];
    ArenaBehavior *currentAttack;   /* 0x18 */
    ArenaBehavior *nextAttack;      /* 0x1C */
    const MEAttackConfig *nextConfig; /* 0x20 */
    unsigned char attackCount;      /* 0x24 */
    ArenaBehavior *attacks[5];      /* 0x28 */
    const MEAttackConfig *configs[5]; /* 0x3C */
} ArenaMeleeEtiquette;

extern VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern int rand(void);

static __inline__ void ToPoint(VEC4 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = 1.0f;
}

static __inline__ float DistanceSquared2D(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

/* Squared distance from the object to the target, height left out. */
static __inline__ float TargetDistanceSquared(const Moby *moby)
{
    VEC4 target;

    ToPoint(&target, ENEMYTARGET_GetTargetPos__FUi(0));
    return DistanceSquared2D(&moby->pos, (VEC3 *)&target);
}

static __inline__ int CanActivate(ArenaBehavior *behavior)
{
    return behavior->vtbl->canActivate.call((char *)behavior + behavior->vtbl->canActivate.delta);
}

void CalculateNextAttack__19ArenaMeleeEtiquette(ArenaMeleeEtiquette *self)
{
    Moby *moby = self->machine->moby;
    float weights[5];
    float total = 0.0f;
    float choice;

    self->nextAttack = 0;
    {
        unsigned int i;

        for (i = 0; i < self->attackCount; i++) {
            ArenaBehavior *attack = self->attacks[i];

            if (CanActivate(attack)) {
                const MEAttackConfig *config = self->configs[i];
                float distance = TargetDistanceSquared(moby);

                if (!(distance > config->minDistance * config->minDistance
                      && distance < config->maxDistance * config->maxDistance)) {
                    weights[i] = 0.0f;
                } else {
                    weights[i] = self->currentAttack == attack ? config->repeatWeight : config->weight;
                    total += weights[i];
                }
            } else {
                weights[i] = 0.0f;
            }
        }
    }
    choice = total * (rand() * 4.65661287e-10f);
    {
        unsigned int i;

        for (i = 0; i < self->attackCount; i++) {
            if (choice < weights[i]) {
                self->nextAttack = self->attacks[i];
                self->nextConfig = self->configs[i];
                break;
            }
            choice -= weights[i];
        }
    }
}
