/* CanActivate__20SpiderBot_RushAttack -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The rush can start when no other enemy is attacking, the enemy controller has
 * given this spider bot its turn and the common rush attack agrees.
 */

/* One attack slot of the enemy controller. */
typedef struct AttackSlot {
    char pad_00[0x1A];
    unsigned char flags;                    /* 0x1A */
    char pad_1B[5];
} AttackSlot;

typedef struct ControllerData {
    AttackSlot slots[12];                   /* 0x000 */
} ControllerData;

typedef struct Moby {
    char pad_00[0x58];
    ControllerData *data;                   /* 0x58 */
} Moby;

typedef struct SpiderBotState {
    char pad_00[0x20];
    Moby *controller;                       /* 0x20 */
    char pad_24[0x1C];
    unsigned int slot;                      /* 0x40 */
} SpiderBotState;

typedef struct SpiderBotMoby {
    char pad_00[0x58];
    SpiderBotState *state;                  /* 0x58 */
} SpiderBotMoby;

typedef struct StateMachine {
    char pad_00[0x10];
    SpiderBotMoby *moby;                    /* 0x10 */
} StateMachine;

typedef struct SpiderBot_RushAttack {
    int unk_00;                             /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} SpiderBot_RushAttack;

/* A truth value as the attack hands it on. */
typedef struct Bool {
    unsigned char value;
} Bool;

extern int EnemyController_IsAnyEnemyAttacking__FP4Moby(Moby *controller);
extern int CanActivate__15ArenaRushAttack(SpiderBot_RushAttack *self);

static __inline__ unsigned long long TestBit(unsigned long long flags, int bit)
{
    return (flags >> bit) & 1;
}

int CanActivate__20SpiderBot_RushAttack(SpiderBot_RushAttack *self)
{
    SpiderBotState *state = self->machine->moby->state;
    Bool result;

    result.value = 0;
    if (!EnemyController_IsAnyEnemyAttacking__FP4Moby(state->controller)
        && TestBit(state->controller->data->slots[state->slot].flags, 7)) {
        result.value = CanActivate__15ArenaRushAttack(self) != 0;
    }
    return result.value;
}
