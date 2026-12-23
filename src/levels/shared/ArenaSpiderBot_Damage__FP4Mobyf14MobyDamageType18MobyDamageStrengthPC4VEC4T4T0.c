/* ArenaSpiderBot_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 1008 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Flashes the spider bot red and takes the damage from its health, then knocks it
 * back into its death, heavy hit or light hit state according to the blow's strength.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct Navigate Navigate;
typedef struct LaunchAnims LaunchAnims;

typedef struct Moby {
    char pad_00[0x54];
    Navigate *navigate;             /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct State State;

typedef struct ArenaStateMachine {
    int unk_00;                     /* 0x00 */
    State *current;                 /* 0x04 */
} ArenaStateMachine;

typedef struct ArenaGetHit {
    char pad_00[0x18];
} ArenaGetHit;

typedef struct SpiderBotState {
    float health;                   /* 0x000 */
    char pad_004[0x124];
    ArenaStateMachine machine;      /* 0x128 */
    char pad_130[0x150];
    char unk_280[0xCC];             /* 0x280, a state that ignores hits */
    ArenaGetHit death;              /* 0x34C */
    char pad_364[0x14];
    ArenaGetHit lightHit;           /* 0x378 */
    ArenaGetHit heavyHit;           /* 0x390 */
} SpiderBotState;

extern char G_MobyFlash_DefaultParams[];
extern const float D_L03_002D5C00[];
extern const float D_L03_002D5C10[];
extern const float D_L03_002D5C20[];
extern const float D_L03_002D5C30[];
extern const float D_L03_002D5C40[];
extern const float D_L03_002D5C50[];
extern const LaunchAnims D_L03_002D5C60;

extern void MobyColor_Flash__FP4MobyUiPC15MobyFlashParamsb(Moby *moby, unsigned int color,
                                                           const void *params, int flag);
extern int HandleDamage__17ArenaStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    ArenaStateMachine *machine, float damage, int type, int strength, const VEC4 *position,
    const VEC4 *direction, Moby *attacker);
extern void SetActiveState__12StateMachineP5State(ArenaStateMachine *machine, void *state);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int CanActivate__11ArenaGetHit(const ArenaGetHit *self);
extern void MarkFrameAsHit__11ArenaGetHit(ArenaGetHit *self);
extern void StartKnockback__11ArenaGetHitP8NavigatefffPC4VEC4T514MobyDamageTypeP4MobyPC11LaunchAnims(
    ArenaGetHit *self, Navigate *navigate, float duration, float speed, float height,
    const VEC4 *position, const VEC4 *direction, int type, Moby *attacker,
    const LaunchAnims *anims);

/* Whether the machine is in the given state. */
static __inline__ int IsActive(const ArenaStateMachine *machine, const void *state)
{
    return machine->current == state;
}

/* The state machine answers -1 when no state handled the damage. */
static __inline__ int WasHandled(int result)
{
    return result != -1;
}

/* One-byte truth value. */
typedef struct HitCheck {
    unsigned char ready;            /* 0x00 */
} HitCheck;

static __inline__ HitCheck CanTakeHeavyHit(const SpiderBotState *state, int strong)
{
    HitCheck check;

    check.ready = strong && CanActivate__11ArenaGetHit(&state->heavyHit);
    return check;
}

static __inline__ HitCheck CanTakeLightHit(const Moby *self, const SpiderBotState *state,
                                           int strength)
{
    HitCheck check;

    check.ready = strength != 0 && (self->flags & 0x1000000) == 0
        && CanActivate__11ArenaGetHit(&state->lightHit);
    return check;
}

int ArenaSpiderBot_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float damage, int type, int strength, const VEC4 *position,
    const VEC4 *direction, Moby *attacker)
{
    Navigate *navigate = self->navigate;
    SpiderBotState *state = self->state;
    int result;

    MobyColor_Flash__FP4MobyUiPC15MobyFlashParamsb(self, 0xFF0000FF, G_MobyFlash_DefaultParams, 0);

    result = HandleDamage__17ArenaStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
        &state->machine, damage, type, strength, position, direction, attacker);
    if (WasHandled(result))
        return result;

    state->health -= damage;
    if (IsActive(&state->machine, &state->death))
        return 2;

    if (state->health <= 0.0f) {
        SetActiveState__12StateMachineP5State(&state->machine, &state->death);
        if (type == 10) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            return 3;
        }
        if (type == 18) {
            StartKnockback__11ArenaGetHitP8NavigatefffPC4VEC4T514MobyDamageTypeP4MobyPC11LaunchAnims(
                &state->death, navigate, 10.0f, D_L03_002D5C40[strength], D_L03_002D5C50[strength],
                position, direction, type, attacker, &D_L03_002D5C60);
        } else {
            StartKnockback__11ArenaGetHitP8NavigatefffPC4VEC4T514MobyDamageTypeP4MobyPC11LaunchAnims(
                &state->death, navigate, 10.0f, D_L03_002D5C00[strength], D_L03_002D5C10[strength],
                position, direction, type, attacker, &D_L03_002D5C60);
        }
        return 3;
    }

    if (!IsActive(&state->machine, state->unk_280)) {
        if (CanTakeHeavyHit(state, strength >= 3).ready) {
            SetActiveState__12StateMachineP5State(&state->machine, &state->heavyHit);
            if (type == 18) {
                StartKnockback__11ArenaGetHitP8NavigatefffPC4VEC4T514MobyDamageTypeP4MobyPC11LaunchAnims(
                    &state->heavyHit, navigate, 10.0f, D_L03_002D5C40[strength],
                    D_L03_002D5C50[strength], position, direction, type, attacker,
                    &D_L03_002D5C60);
            } else {
                StartKnockback__11ArenaGetHitP8NavigatefffPC4VEC4T514MobyDamageTypeP4MobyPC11LaunchAnims(
                    &state->heavyHit, navigate, 10.0f, D_L03_002D5C20[strength],
                    D_L03_002D5C30[strength], position, direction, type, attacker,
                    &D_L03_002D5C60);
            }
            MarkFrameAsHit__11ArenaGetHit(&state->lightHit);
            return 2;
        }

        if (CanTakeLightHit(self, state, strength).ready) {
            SetActiveState__12StateMachineP5State(&state->machine, &state->lightHit);
            if (type == 18) {
                StartKnockback__11ArenaGetHitP8NavigatefffPC4VEC4T514MobyDamageTypeP4MobyPC11LaunchAnims(
                    &state->lightHit, navigate, 10.0f, D_L03_002D5C40[strength],
                    D_L03_002D5C50[strength], position, direction, type, attacker,
                    &D_L03_002D5C60);
            } else {
                StartKnockback__11ArenaGetHitP8NavigatefffPC4VEC4T514MobyDamageTypeP4MobyPC11LaunchAnims(
                    &state->lightHit, navigate, 10.0f, D_L03_002D5C20[strength],
                    D_L03_002D5C30[strength], position, direction, type, attacker,
                    &D_L03_002D5C60);
            }
            MarkFrameAsHit__11ArenaGetHit(&state->heavyHit);
        }
    }
    return 2;
}
