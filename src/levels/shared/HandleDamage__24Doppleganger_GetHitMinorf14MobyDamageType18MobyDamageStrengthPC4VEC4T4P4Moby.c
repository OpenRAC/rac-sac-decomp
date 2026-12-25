/* HandleDamage__24Doppleganger_GetHitMinorf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a hit while this reaction is running, destroying the doppleganger when its
 * health runs out; otherwise the basic reaction handles it if the disguise matches.
 * Returns 3 when destroyed, 2 when only hurt and -1 when the hit is not for it.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct DopplegangerState {
    float health;                   /* 0x00 */
    char pad_04[0x39];
    unsigned char revealed;         /* 0x3D */
} DopplegangerState;

typedef struct Moby {
    char pad_00[0x58];
    DopplegangerState *state;       /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[4];
    void *active;                   /* 0x04 */
    char pad_08[8];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct Doppleganger_GetHitMinor {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
    char pad_08[0xC];
    unsigned char revealed;         /* 0x14 */
} Doppleganger_GetHitMinor;

extern void Doppleganger_Destroy__FP4Moby(Moby *moby);
extern int HandleDamage__17ReallyBasicGetHitf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    Doppleganger_GetHitMinor *self, float damage, int type, int strength,
    const VEC4 *pos, const VEC4 *dir, Moby *source);

static __inline__ int TakeDamage(DopplegangerState *state, float damage)
{
    state->health -= damage;
    return state->health <= 0.0f;
}

int HandleDamage__24Doppleganger_GetHitMinorf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    Doppleganger_GetHitMinor *self, float damage, int type, int strength,
    const VEC4 *pos, const VEC4 *dir, Moby *source)
{
    Moby *moby = self->machine->moby;
    DopplegangerState *state = moby->state;

    if (self->machine->active == self) {
        if (TakeDamage(state, damage)) {
            Doppleganger_Destroy__FP4Moby(moby);
            return 3;
        }
        return 2;
    }
    if (state->revealed == self->revealed)
        return HandleDamage__17ReallyBasicGetHitf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
            self, damage, type, strength, pos, dir, source);
    return -1;
}
