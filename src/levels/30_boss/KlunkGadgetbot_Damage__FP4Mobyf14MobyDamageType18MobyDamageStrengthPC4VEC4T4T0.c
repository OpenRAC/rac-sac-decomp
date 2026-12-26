/* KlunkGadgetbot_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages Klunk's Gadgetbot unless it is already defeated, and marks it as defeated when no health
 * is left.
 * When the damage is more than the health, it is cut to the health there was, as in the damage
 * function of the leak in the dam; nothing reads it after that. The compiler removed this step. In
 * the retail code it only shows in the order of two instructions: the new health is stored in
 * front of its comparison with zero, and not behind it.
 */

typedef struct VEC4 VEC4;

typedef struct GadgetbotState {
    float health;                   /* 0x00 */
} GadgetbotState;

typedef struct Moby {
    char pad_00[0x58];
    GadgetbotState *state;          /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

/* Takes the damage off the health; tells whether nothing is left. The damage is cut to the health there was. */
static __inline__ int LoseHealth(float *health, float *damage)
{
    *health -= *damage;
    if (*health < 0.0f)
        *damage += *health;
    return *health <= 0.0f;
}

int KlunkGadgetbot_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self, float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source)
{
    GadgetbotState *state = self->state;
    unsigned char defeated;

    if (self->flags & 8)
        return 1;
    defeated = LoseHealth(&state->health, &damage);
    if (defeated) {
        self->flags |= 8;
        state->health = 0.0f;
        return 3;
    }
    return 2;
}
