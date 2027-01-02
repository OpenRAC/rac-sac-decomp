/* QWARK_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 1148 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Damages the player as Qwark: an optional callback may answer first, then his
 * health drops, and he either dies or is thrown back away from the blow. Returns
 * what became of the hit.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct Moby {
    char pad_00[0x64];
    unsigned int flags;                     /* 0x64 */
} Moby;

typedef struct State { int unk_00[3]; } State;

typedef struct StateMachine {
    int unk_00;
    State *state;                           /* 0x04 */
} StateMachine;

struct PLAYER;

typedef int (*DamageFn)(struct PLAYER *player, float *damage, int *type, int *strength, const VEC4 *pos, const VEC4 *direction, Moby *source);

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 pos;                               /* 0x030 */
    char pad_03C[0x224];
    Moby *moby;                             /* 0x260 */
    unsigned int abilities;                 /* 0x264 */
    char pad_268[0xC];
    float health;                           /* 0x274 */
    char pad_278[4];
    VEC3 hitDirection;                      /* 0x27C */
    char pad_288[4];
    int hitTimer;                           /* 0x28C */
    char pad_290[4];
    float unk_294;                          /* 0x294 */
    unsigned char unk_298;                  /* 0x298 */
    char pad_299[0x813];
    DamageFn onDamage;                      /* 0xAAC */
    char pad_AB0[8];
    StateMachine states;                    /* 0xAB8 */
    char pad_AC0[0x54];
    State stateHit;                         /* 0xB14 */
    State stateDead;                        /* 0xB20 */
    char pad_B2C[0x68];
    State state_B94;                        /* 0xB94 */
    State state_BA0;                        /* 0xBA0 */
} PLAYER;

extern int G_levelId;
extern unsigned char g_skillPointTempData[];
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void GLOBALVARS_CountPlayerDeath__Fv(void);
extern void GLOBALVARS_ResetBoltMultiplier__Fv(void);
extern void OperaTicketManager_NotifyQwarkWasDamage__Fv(void);
extern float sqrtf(float x);

/* Lowers a value, but never below its limit. */
#define LOWER(value, amount, low) \
    do { \
        (value) -= (amount); \
        if ((value) < (low)) { \
            (value) = (low); \
        } \
    } while (0)

static __inline__ void LoseHealth(PLAYER *player, float amount)
{
    LOWER(player->health, amount, 0.0f);
}

static __inline__ State *GetActiveState(const StateMachine *machine)
{
    return machine->state;
}

static __inline__ int IsAnswer(int result)
{
    return result != -1;
}

static __inline__ void Negate(VEC3 *out, const VEC4 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC4 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSquared < 1.0f / 1048576.0f)) {
        float length = sqrtf(lengthSquared);
        float scale = 1.0f / length;

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

int QWARK_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(PLAYER *player, float damage, int type, int strength, const VEC4 *pos, const VEC4 *direction, Moby *source)
{
    State *state;

    if (!(player->abilities & 0x8000)) {
        return 0;
    }
    if (player->hitTimer != 0) {
        return 0;
    }
    state = GetActiveState(&player->states);
    if (state == &player->stateDead) {
        return 1;
    }
    if (state == &player->state_B94 || state == &player->state_BA0) {
        return 0;
    }
    if (player->onDamage != 0) {
        int result = player->onDamage(player, &damage, &type, &strength, pos, direction, source);

        if (IsAnswer(result)) {
            return result;
        }
    }
    if (G_levelId == 18) {
        if (g_skillPointTempData[13] > 0 && g_skillPointTempData[13] < 64) {
            g_skillPointTempData[13] = 0x80;
        }
    }
    GLOBALVARS_ResetBoltMultiplier__Fv();
    if (strength == 0) {
        player->unk_294 = 0.0f;
    } else {
        player->unk_294 = 0.05f;
    }
    LoseHealth(player, damage);
    if (player->health == 0.0f) {
        SetActiveState__12StateMachineP5State(&player->states, &player->stateDead);
        GLOBALVARS_CountPlayerDeath__Fv();
        if (player->moby != 0) {
            player->moby->flags |= 8;
        }
        return 3;
    }
    if (G_levelId == 18 && damage > 0.0f) {
        OperaTicketManager_NotifyQwarkWasDamage__Fv();
    }
    player->hitTimer = 75;
    if (type == 1) {
        Negate(&player->hitDirection, direction);
        Normalize(&player->hitDirection);
        player->unk_298 = 0;
    }
    if (type == 0 || type == 12) {
        Subtract(&player->hitDirection, pos, &player->pos);
        Normalize(&player->hitDirection);
        player->unk_298 = 0;
    }
    if (type == 2) {
        Subtract(&player->hitDirection, pos, &player->pos);
        Normalize(&player->hitDirection);
        player->unk_298 = 1;
    }
    if (strength != 0) {
        SetActiveState__12StateMachineP5State(&player->states, &player->stateHit);
    }
    return 2;
}
