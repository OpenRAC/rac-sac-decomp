/* Begin__19ArenaMeleeEtiquette -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the etiquette: starts the enemy's chase unless its flag is already set, clears
 * the owner's ready flag and five other fields, picks one of two moves at random, makes
 * the next attack the current one and blends to the configured animation.
 */

typedef struct AnimData AnimData;
typedef struct ArenaBehavior ArenaBehavior;

/* One enemy handled by an enemy controller. */
typedef struct ControlledEnemy {
    char pad_00[0x1A];
    unsigned short flags;           /* 0x1A */
    char pad_1C[0x4];
} ControlledEnemy;

typedef struct Moby {
    char pad_00[0x58];
    ControlledEnemy *state;         /* 0x58 */
} Moby;

typedef struct StateOwner {
    unsigned char move;             /* 0x00 */
    unsigned char ready;            /* 0x01 */
    int field_04;                   /* 0x04 */
    int field_08;                   /* 0x08 */
    int field_0C;                   /* 0x0C */
    int field_10;                   /* 0x10 */
    char pad_14[0x10];
    int field_24;                   /* 0x24 */
} StateOwner;

typedef struct StateMachine {
    char pad_00[0xC];
    StateOwner *owner;              /* 0x0C */
} StateMachine;

typedef struct ArenaMeleeEtiquetteConfig {
    const AnimData *anim;           /* 0x00 */
} ArenaMeleeEtiquetteConfig;

typedef struct ArenaMeleeEtiquette {
    int field_00;                   /* 0x00 */
    StateMachine *machine;          /* 0x04 */
    char pad_08[0x8];
    const ArenaMeleeEtiquetteConfig *config; /* 0x10 */
    int field_14;                   /* 0x14 */
    ArenaBehavior *currentAttack;   /* 0x18 */
    ArenaBehavior *nextAttack;      /* 0x1C */
    char pad_20[0x30];
    Moby *controller;               /* 0x50 */
    unsigned int enemyIndex;        /* 0x54 */
} ArenaMeleeEtiquette;

extern int rand(void);
extern void EnemyController_StartChase__FP4MobyUi(Moby *controller, unsigned int index);
extern void BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(ArenaMeleeEtiquette *self, const AnimData *anim,
                                                      int restart, int loop, float time);

static __inline__ void EnsureChase(Moby *controller, unsigned int index)
{
    ControlledEnemy *enemy = &controller->state[index];

    if (!(enemy->flags & 1))
        EnemyController_StartChase__FP4MobyUi(controller, index);
}

static __inline__ int RandomBelow(int limit)
{
    return rand() % limit;
}

void Begin__19ArenaMeleeEtiquette(ArenaMeleeEtiquette *self)
{
    StateOwner *owner = self->machine->owner;

    EnsureChase(self->controller, self->enemyIndex);
    owner->field_24 = 0;
    owner->ready = 0;
    owner->field_04 = 0;
    owner->field_08 = 0;
    owner->field_0C = 0;
    owner->field_10 = 0;
    if (RandomBelow(2))
        owner->move = 3;
    else
        owner->move = 4;
    self->currentAttack = self->nextAttack;
    BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->config->anim, 0, 1, 0.0f);
}
