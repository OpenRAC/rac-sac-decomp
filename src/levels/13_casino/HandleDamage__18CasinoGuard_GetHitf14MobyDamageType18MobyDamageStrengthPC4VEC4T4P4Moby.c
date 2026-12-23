/* HandleDamage__18CasinoGuard_GetHitf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enters the hit state when the damage has an accepted type and strength and the
 * previous hit is long enough ago. Returns 0 when the hit is taken, otherwise -1.
 */

struct State;
struct Moby;
struct VEC4;

typedef struct StateMachine {
    char pad_00[4];
    struct State *active;           /* 0x04 */
} StateMachine;

typedef struct GetHitParams {
    char pad_00[4];
    unsigned int minInterval;       /* 0x04 */
    int typeMask;                   /* 0x08 */
    int strengthMask;               /* 0x0C */
} GetHitParams;

typedef struct State {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
    char pad_08[4];
    GetHitParams *params;           /* 0x0C */
    unsigned int lastHitFrame;      /* 0x10 */
} State;

extern unsigned int g_frameCount;
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);

static __inline__ int HasFlag(int flag, int mask)
{
    return (flag & mask) != 0;
}

int HandleDamage__18CasinoGuard_GetHitf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    State *self, float damage, int type, int strength, const struct VEC4 *direction,
    const struct VEC4 *impact, struct Moby *source)
{
    if (HasFlag(1 << type, self->params->typeMask)
        && HasFlag(1 << strength, self->params->strengthMask)) {
        if (self->machine->active != self
            && g_frameCount - self->lastHitFrame > self->params->minInterval) {
            SetActiveState__12StateMachineP5State(self->machine, self);
            return 0;
        }
    }
    return -1;
}
