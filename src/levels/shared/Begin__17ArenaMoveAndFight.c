/* Begin__17ArenaMoveAndFight -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the move and fight behaviour: clears its transient data, joins the
 * ranged fighters of the controller and picks the next attack.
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

typedef struct MoveAndFightData {
    int field_00;                    /* 0x00 */
    float field_04;                  /* 0x04 */
    float field_08;                  /* 0x08 */
    float field_0C;                  /* 0x0C */
    unsigned char field_10;          /* 0x10 */
} MoveAndFightData;

typedef struct StateMachine {
    char pad_00[0xC];
    MoveAndFightData *data;          /* 0x0C */
} StateMachine;

typedef struct EnemySlot {
    char pad_00[0x1A];
    unsigned short flags;            /* 0x1A */
    char pad_1C[0x4];
} EnemySlot;

typedef struct Moby {
    char pad_00[0x58];
    EnemySlot *state;                /* 0x58 */
} Moby;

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

extern void EnemyController_StartRanged__FP4MobyUi(struct Moby *controller, unsigned int index);
extern void CalculateNextAttack__17ArenaMoveAndFight(ArenaMoveAndFight *self);

static __inline__ int IsRanged(const Moby *controller, unsigned int index)
{
    const EnemySlot *slot = &controller->state[index];
    int flags = slot->flags;

    return (flags >> 5) & 1;
}

void Begin__17ArenaMoveAndFight(ArenaMoveAndFight *self)
{
    MoveAndFightData *data = self->machine->data;

    data->field_04 = 0.0f;
    data->field_08 = 0.0f;
    data->field_0C = 0.0f;
    if (!IsRanged(self->controller, self->controllerIndex))
        EnemyController_StartRanged__FP4MobyUi(self->controller, self->controllerIndex);
    if (self->nextAttack != 0)
        self->lastAttack = self->nextAttack;
    data->field_10 = 0;
    data->field_00 = 0;
    CalculateNextAttack__17ArenaMoveAndFight(self);
}
