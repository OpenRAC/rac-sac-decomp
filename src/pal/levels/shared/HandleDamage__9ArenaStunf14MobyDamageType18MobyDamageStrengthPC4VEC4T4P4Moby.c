/* HandleDamage__9ArenaStunf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 288 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Takes damage off an arena enemy that survives it; a stunning hit starts the stun
 * or restarts its timer.
 */

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int id;                /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyInfo {
    char pad_00[0x3C];
    unsigned int flags;             /* 0x3C */
} MobyInfo;

typedef struct MobyType {
    int unk_00;
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x8];
    MobyInfo *info;                 /* 0x10 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0x13];
    struct Enemy *state;            /* 0x58 */
    char pad_5C[0x8];
    int flags;                      /* 0x64 */
    int animTable;                  /* 0x68 */
} Moby;

typedef struct StunData {
    int timer;                      /* 0x00 */
    unsigned char savedFlag;        /* 0x04 */
    int savedTable;                 /* 0x08 */
    unsigned char side;             /* 0x0C */
} StunData;

struct StateMachine {
    struct State *first;            /* 0x00 */
    struct State *current;          /* 0x04 */
    struct State *previous;         /* 0x08 */
    StunData *data;                 /* 0x0C */
    Moby *moby;                     /* 0x10 */
};

typedef struct StunConfig {
    unsigned int anim;              /* 0x00 */
    float start;                    /* 0x04 */
} StunConfig;

typedef struct State {
    int unk_00;
    struct StateMachine *machine;   /* 0x04 */
    char pad_08[0x8];
    const StunConfig *config;       /* 0x10 */
} State;

typedef struct Enemy {
    float health;                   /* 0x00 */
} Enemy;

typedef struct VEC4 VEC4;

extern void SetActiveState__12StateMachineP5State(struct StateMachine *machine, State *state);

static __inline__ int GetStunTime(Moby *moby)
{
    unsigned int id = moby->type->forms[moby->form].id;
    int isHeavy = 0;

    if (id == 0xEBDE9250 || id == 0x678A6238 || id == 0x51798081 || id == 0x0E49420F
        || id == 0xB959F1EE || id == 0x93DC5219) {
        isHeavy = 1;
    }
    return isHeavy ? 25 : 50;
}

static __inline__ Enemy *GetEnemy(Moby *moby)
{
    return (moby->type->info->flags & 0x10000) ? moby->state : 0;
}

int HandleDamage__9ArenaStunf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    State *self, float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source)
{
    Moby *moby = self->machine->moby;
    Enemy *enemy = GetEnemy(moby);

    if (enemy->health <= damage) {
        return -1;
    }
    if (self->machine->current == self) {
        enemy->health -= damage;
        if (type == 19) {
            StunData *data = self->machine->data;

            data->timer = GetStunTime(moby);
        }
        return 2;
    }
    if (type == 19) {
        enemy->health -= damage;
        SetActiveState__12StateMachineP5State(self->machine, self);
        return 2;
    }
    return -1;
}
