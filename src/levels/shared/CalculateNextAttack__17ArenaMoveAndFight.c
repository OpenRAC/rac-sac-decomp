/* CalculateNextAttack__17ArenaMoveAndFight -- 452 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the next attack at random among those that can start, by their weights;
 * the attack used last has its own weight.
 */

struct Moby;
struct Navigate;
struct ArenaBehavior;

typedef struct AttackConfig {
    float weight;                    /* 0x00 */
    float repeatWeight;              /* 0x04 */
    unsigned char field_08;          /* 0x08 */
} AttackConfig;

typedef struct ArenaMoveAndFightConfig {
    char pad_00[0x10];
    float attackDelay;               /* 0x10 */
} ArenaMoveAndFightConfig;

typedef struct ArenaBehaviorVtable {
    char pad_00[0x10];
    short canActivateOffset;         /* 0x10 */
    int (*canActivate)(void *self);  /* 0x14 */
} ArenaBehaviorVtable;

typedef struct ArenaBehavior {
    char pad_00[0x8];
    const ArenaBehaviorVtable *vtable; /* 0x08 */
} ArenaBehavior;

typedef struct ArenaMoveAndFight {
    int field_00;                    /* 0x00 */
    struct StateMachine *machine;    /* 0x04 */
    const void *vtable;              /* 0x08 */
    unsigned char field_0C;          /* 0x0C */
    const ArenaMoveAndFightConfig *config; /* 0x10 */
    struct Navigate *navigate;       /* 0x14 */
    struct Moby *controller;         /* 0x18 */
    unsigned int controllerIndex;    /* 0x1C */
    float attackTimer;               /* 0x20 */
    struct ArenaBehavior *lastAttack; /* 0x24 */
    struct ArenaBehavior *nextAttack; /* 0x28 */
    AttackConfig *nextConfig;        /* 0x2C */
    unsigned char attackCount;       /* 0x30 */
    struct ArenaBehavior *attacks[5]; /* 0x34 */
    AttackConfig attackConfigs[5];   /* 0x48 */
} ArenaMoveAndFight;

extern int rand(void);

static __inline__ int CanActivate(ArenaBehavior *behavior)
{
    return behavior->vtable->canActivate((char *)behavior + behavior->vtable->canActivateOffset);
}

void CalculateNextAttack__17ArenaMoveAndFight(ArenaMoveAndFight *self)
{
    float weights[5];

    if (self->attackTimer == 0.0f) {
        float total = 0.0f;
        int numActive = 0;
        unsigned int i;

        for (i = 0; i < self->attackCount; i++) {
            ArenaBehavior *attack = self->attacks[i];
            const AttackConfig *config = &self->attackConfigs[i];

            if (CanActivate(attack)) {
                weights[i] = self->lastAttack == attack ? config->repeatWeight : config->weight;
                numActive++;
                total += weights[i];
            } else {
                weights[i] = 0.0f;
            }
        }
        if (numActive != 0) {
            float pick = total * (rand() * (1.0f / 2147483648.0f));
            unsigned int j;

            for (j = 0; j < self->attackCount; j++) {
                if (pick <= weights[j]) {
                    self->nextAttack = self->attacks[j];
                    self->nextConfig = &self->attackConfigs[j];
                    break;
                }
                pick -= weights[j];
            }
        } else {
            self->nextAttack = 0;
            self->nextConfig = 0;
        }
    } else {
        self->nextAttack = 0;
        self->nextConfig = 0;
    }
}
