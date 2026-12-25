/* HandleDamage__10Hypnotizedf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages a hypnotized enemy. A deadly hit, a goop hit and any hit during a full
 * alert are left to the other states. While the enemy is hypnotized a hit takes
 * health and wakes it up; another hypnotizing hit only changes the attacker. An
 * enemy in another state becomes hypnotized.
 */

typedef struct EnemyContent {
    float health;                       /* 0x00 */
} EnemyContent;

typedef struct MobyDef {
    char pad_00[0x3C];
    unsigned int flags;                 /* 0x3C */
} MobyDef;

typedef struct MobyType {
    char pad_00[0x10];
    MobyDef *def;                       /* 0x10 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                     /* 0x40 */
    char pad_44[0x14];
    EnemyContent *state;                /* 0x58 */
} Moby;

typedef struct Hypnotized Hypnotized;

typedef struct HypnotizedData {
    char pad_00[4];
    unsigned int phase;                 /* 0x04 */
} HypnotizedData;

typedef struct StateMachine {
    char pad_00[4];
    Hypnotized *current;                /* 0x04 */
    char pad_08[4];
    HypnotizedData *data;               /* 0x0C */
    Moby *moby;                         /* 0x10 */
} StateMachine;

typedef struct Alert_Data {
    char pad_00[0x10];
    int level;                          /* 0x10 */
} Alert_Data;

struct Hypnotized {
    void *unk_00;
    StateMachine *machine;              /* 0x04 */
    void *unk_08;
    void *config;                       /* 0x0C */
    Alert_Data *alert;                  /* 0x10 */
    Moby *attacker;                     /* 0x14 */
};

extern void SetActiveState__12StateMachineP5State(StateMachine *machine, Hypnotized *state);

int HandleDamage__10Hypnotizedf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    Hypnotized *self, float damage, int type, int strength, const void *from, const void *dir, Moby *attacker)
{
    Moby *moby = self->machine->moby;
    float *health = 0;

    if (moby->type->def->flags & 0x4000)
        health = &moby->state->health;

    if (*health <= damage || type == 14 || (self->alert != 0 && self->alert->level == 3))
        return -1;
    if (self->machine->current == self) {
        HypnotizedData *data;

        *health -= damage;
        data = self->machine->data;
        if (type == 19)
            self->attacker = attacker;
        else
            data->phase = 1;
        return 2;
    }
    if (type == 19) {
        *health -= damage;
        SetActiveState__12StateMachineP5State(self->machine, self);
        self->attacker = attacker;
        return 2;
    }
    return -1;
}
