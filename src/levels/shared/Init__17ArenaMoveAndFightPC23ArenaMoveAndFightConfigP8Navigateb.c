/* Init__17ArenaMoveAndFightPC23ArenaMoveAndFightConfigP8Navigateb -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the move and fight behaviour without attacks and without an enemy
 * controller.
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

void Init__17ArenaMoveAndFightPC23ArenaMoveAndFightConfigP8Navigateb(ArenaMoveAndFight *self,
    const ArenaMoveAndFightConfig *config, struct Navigate *navigate, int flag)
{
    unsigned int i;

    self->config = config;
    self->navigate = navigate;
    self->controller = 0;
    self->controllerIndex = 0xFF;
    self->lastAttack = 0;
    self->nextAttack = 0;
    self->nextConfig = 0;
    self->attackCount = 0;
    self->attackTimer = config->attackDelay;
    for (i = 0; i < 5; i++)
        self->attacks[i] = 0;
    self->field_0C = flag;
}
