/* HandleDamage__16ReallyBasicDeathf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets damage that uses up the health of the moby kill it: stores the new health,
 * enters the death state and returns 3. Returns 1 when the moby is already dying,
 * and -1, with nothing changed, when it would survive.
 */

struct VEC4;
struct State;

/* The first word of the data of a moby that can be hurt. */
typedef struct Health {
    float amount;                           /* 0x00 */
} Health;

typedef struct MobyClass {
    char pad_00[0x3C];
    unsigned int flags;                     /* 0x3C */
} MobyClass;

typedef struct MobyType {
    char pad_00[0x10];
    MobyClass *info;                        /* 0x10 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                         /* 0x40 */
    char pad_44[0x58 - 0x44];
    Health *health;                         /* 0x58 */
} Moby;

typedef struct StateMachine {
    struct State *first;                    /* 0x00 */
    struct State *current;                  /* 0x04 */
    struct State *previous;                 /* 0x08 */
    void *memory;                           /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct ReallyBasicDeath {
    int field_00;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} ReallyBasicDeath;

extern void SetActiveState__12StateMachineP5State(StateMachine *machine, struct State *state);

/* Only mobys of a class that can be hurt have a health. */
static __inline__ Health *GetHealth(Moby *moby)
{
    Health *health = 0;

    if (moby->type->info->flags & 0x4000)
        health = moby->health;
    return health;
}

int HandleDamage__16ReallyBasicDeathf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(ReallyBasicDeath *self,
    float damage, int type, int strength, const struct VEC4 *direction, const struct VEC4 *impact, Moby *source)
{
    Health *health = GetHealth(self->machine->moby);
    float left;

    if (self->machine->current == (struct State *)self)
        return 1;
    left = health->amount - damage;
    if (left <= 0.0f) {
        health->amount = left;
        SetActiveState__12StateMachineP5State(self->machine, (struct State *)self);
        return 3;
    }
    return -1;
}
