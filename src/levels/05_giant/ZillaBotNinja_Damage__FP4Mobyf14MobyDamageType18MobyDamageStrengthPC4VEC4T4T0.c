/* ZillaBotNinja_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages a ninja: it is knocked back, staggers or explodes. Returns what
 * became of the hit.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct NinjaState {
    float health;           /* 0x00 */
} NinjaState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;     /* 0x45 */
    char pad_46[0x12];
    NinjaState *state;      /* 0x58 */
    char pad_5C[0x14];
    float timer;            /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;             /* 0x260 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void ZillaBotNinja_Knockback__FP4Moby(Moby *self);
extern void ZillaBotNinja_Explode__FP4Moby(Moby *self);

static __inline__ int IsDead(const NinjaState *state)
{
    return state->health <= 0.0f;
}

int ZillaBotNinja_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self, float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *attacker)
{
    NinjaState *state = self->state;
    unsigned char dead;

    if (self->mode == 1 || self->mode == 7) {
        return 0;
    }
    if (type == 2) {
        ZillaBotNinja_Knockback__FP4Moby(self);
        return 3;
    }
    if (self->mode != 2 && self->mode != 3 && self->mode != 5) {
        return 0;
    }
    if (attacker != g_pActivePlayer->moby) {
        state->health -= damage;
    }
    dead = IsDead(state);
    if (dead) {
        ZillaBotNinja_Explode__FP4Moby(self);
        return 3;
    }
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 14, 0.125f, 0, 1, 0.0f);
    self->timer = 0.0f;
    self->mode = 5;
    return 2;
}
