/* HandleDamage__17NinjaBigKnockbackf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ignores damage while the big knockback or the ninja's state at 0x170 is active;
 * otherwise the common knockback handles it.
 */

typedef struct VEC4 VEC4;

typedef struct NinjaState {
    char pad_00[0x170];
    char state_170[0x4];                    /* 0x170 */
} NinjaState;

typedef struct Moby {
    char pad_00[0x58];
    NinjaState *state;                      /* 0x58 */
} Moby;

typedef struct StateMachine {
    void *first;                            /* 0x00 */
    void *current;                          /* 0x04 */
    void *previous;                         /* 0x08 */
    void *data;                             /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct NinjaBigKnockback {
    void *vtable;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} NinjaBigKnockback;

extern int HandleDamage__14BasicKnockbackf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(NinjaBigKnockback *self, float damage, int type, int strength, const VEC4 *position, const VEC4 *direction, Moby *attacker);

int HandleDamage__17NinjaBigKnockbackf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(NinjaBigKnockback *self, float damage, int type, int strength, const VEC4 *position, const VEC4 *direction, Moby *attacker)
{
    StateMachine *machine = self->machine;
    NinjaState *state = machine->moby->state;

    if (machine->current == self || machine->current == &state->state_170) {
        return 0;
    }
    return HandleDamage__14BasicKnockbackf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(self, damage, type, strength, position, direction, attacker);
}
