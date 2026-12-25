/* RATCHET_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 1652 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Applies damage to Ratchet: the damage callback and the shield come first,
 * then health, death and the push direction, and last the state that shows
 * the hit. Returns 0 when nothing happened, 1 when the hit was absorbed, 2
 * when he was hurt and 3 when he died. The hit direction is normalized once by
 * a copy of the general routine that scales through a macro. The result of the
 * shield's own damage handler is not used, and the flag write after the health
 * change happens on every hit.
 */

typedef unsigned long long u64;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct Moby Moby;
typedef struct PLAYER PLAYER;

typedef struct MobyType {
    char pad_00[0x20];
    int (*damage)(Moby *self, float damage, int type, int strength,
                  const VEC4 *position, const VEC4 *direction, Moby *source); /* 0x20 */
} MobyType;

struct Moby {
    char pad_00[0x40];
    MobyType *type;             /* 0x40 */
    char pad_44[0x64 - 0x44];
    unsigned int flags;         /* 0x64 */
};

typedef int (*DamageCallback)(PLAYER *self, float *damage, int *type, int *strength,
                              const VEC4 *position, const VEC4 *direction, Moby *source);

struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x260 - 0x3C];
    union {
        u64 flags;              /* 0x260, the flags are the upper word */
        Moby *moby;             /* 0x260 */
    } u_260;
    char pad_268[0x274 - 0x268];
    float health;               /* 0x274 */
    float maxHealth;            /* 0x278 */
    VEC3 pushDirection;         /* 0x27C */
    char pad_288[0x28C - 0x288];
    unsigned int invulnerableTime; /* 0x28C */
    char pad_290[0x294 - 0x290];
    float unk_294;              /* 0x294 */
    unsigned char unk_298;      /* 0x298 */
    char pad_299[0x2BC - 0x299];
    float swimDepth;            /* 0x2BC */
    char pad_2C0[0xAAC - 0x2C0];
    DamageCallback onDamage;    /* 0xAAC */
    char pad_AB0[0xAB4 - 0xAB0];
    short state;                /* 0xAB4 */
    short nextState;            /* 0xAB6 */
    char pad_AB8[0xB08 - 0xAB8];
    int jumpPhase;              /* 0xB08 */
    char pad_B0C[0xB98 - 0xB0C];
    Moby *shield;               /* 0xB98 */
};

extern unsigned char D_L03_00345324;
extern float g_ratchet_invulnerability_timer;

extern float sqrtf(float x);
extern void GLOBALVARS_ResetBoltMultiplier__Fv(void);
extern void GLOBALVARS_CountPlayerDeath__Fv(void);
extern void RATCHET_OnDamage__Fff(float damage, float unused);
extern void FIRSTPERSON_ExitState__FP6PLAYERb(PLAYER *player, int immediate);
extern void FIRSTPERSON_GetHit__FP6PLAYER(PLAYER *player);
extern void RATCHET_SetDeathState__FP7RATCHET10PLR_STATES(PLAYER *self, int state);
extern void RATCHET_ChangeStates__FP7RATCHET(PLAYER *self);
extern void MAGNABOOTS_GetHit__FP7RATCHET(PLAYER *self);
extern void GRINDRAIL_GetHit__FP7RATCHET(PLAYER *self);
extern void SWIM_GetHit__FP7RATCHET(PLAYER *self);

static __inline__ int IsDyingState(PLAYER *self)
{
    return self->state >= 0x23 && self->state <= 0x2B;
}

static __inline__ int IsHandled(int result)
{
    return result != -1;
}

#define BEGIN_DAMAGE(self, damage, strength, minHealth) \
    do { \
        if ((strength) == 0) { \
            (self)->unk_294 = 0.0f; \
        } else { \
            (self)->unk_294 = 0.05f; \
        } \
        (minHealth) = 0.0f; \
        RATCHET_OnDamage__Fff((damage), (minHealth)); \
    } while (0)

static __inline__ void LoseHealth(PLAYER *self, float amount, float min)
{
    self->health -= amount;
    if (self->health < min) {
        self->health = min;
    }
}

static __inline__ void Copy(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (lengthSquared < 9.5367431640625e-07f) {
        return;
    }
    length = sqrtf(lengthSquared);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

#define SCALE_VECTOR(v, s) \
    do { \
        (v)->x *= (s); \
        (v)->y *= (s); \
        (v)->z *= (s); \
    } while (0)

static __inline__ void NormalizeDirection(VEC3 *v)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (lengthSquared < 9.5367431640625e-07f) {
        return;
    }
    length = sqrtf(lengthSquared);
    scale = 1.0f / length;
    SCALE_VECTOR(v, scale);
}

int RATCHET_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    PLAYER *self, float damage, int type, int strength, const VEC4 *position,
    const VEC4 *direction, Moby *source)
{
    int result;
    float minHealth;

    if (!(self->u_260.flags & ((u64)0x8000 << 32)) || self->invulnerableTime != 0) {
        return 0;
    }
    if (IsDyingState(self)) {
        return 1;
    }
    if (self->onDamage != 0) {
        result = self->onDamage(self, &damage, &type, &strength, position, direction, source);
        if (IsHandled(result)) {
            return result;
        }
    }
    GLOBALVARS_ResetBoltMultiplier__Fv();
    if (self->shield != 0) {
        self->shield->type->damage(self->shield, damage, type, strength, position, direction, source);
        return 1;
    }
    BEGIN_DAMAGE(self, damage, strength, minHealth);
    LoseHealth(self, damage, minHealth);
    D_L03_00345324 = 1;
    if (self->health == 0.0f) {
        if (self->state != 0x30) {
            if (self->state == 0x1F) {
                FIRSTPERSON_ExitState__FP6PLAYERb(self, 0);
            }
            if (type == 3 || type == 0xB) {
                RATCHET_SetDeathState__FP7RATCHET10PLR_STATES(self, 0x25);
            } else {
                self->nextState = 0x24;
            }
            GLOBALVARS_CountPlayerDeath__Fv();
            if (self->u_260.moby != 0) {
                self->u_260.moby->flags |= 8;
            }
        }
        return 3;
    }
    self->invulnerableTime = (unsigned int)g_ratchet_invulnerability_timer;
    if ((self->state >= 0xF && self->state <= 0x11) || self->state == 0x4A
        || self->state == 0x4B || self->state == 0x4C || self->state == 0x46
        || self->state == 0x45 || self->state == 0x44) {
        return 2;
    }
    if (type == 1) {
        Copy(&self->pushDirection, direction);
        NormalizeDirection(&self->pushDirection);
        self->unk_298 = 0;
    }
    if (type == 0 || type == 0xC) {
        Subtract(&self->pushDirection, &self->pos, position);
        Normalize(&self->pushDirection);
        self->unk_298 = 0;
    }
    if (type == 2) {
        Subtract(&self->pushDirection, &self->pos, position);
        Normalize(&self->pushDirection);
        self->unk_298 = 1;
    }
    if (type == 9) {
        self->health = 0.0f;
        RATCHET_SetDeathState__FP7RATCHET10PLR_STATES(self, 0x23);
        return 3;
    }
    if (self->state == 0x1F) {
        FIRSTPERSON_GetHit__FP6PLAYER(self);
        return 2;
    }
    if (self->state == 0x1D) {
        MAGNABOOTS_GetHit__FP7RATCHET(self);
        return 2;
    }
    if (self->state == 0x30) {
        GRINDRAIL_GetHit__FP7RATCHET(self);
        return 2;
    }
    if (self->state == 0x19 || self->swimDepth != 0.0f) {
        SWIM_GetHit__FP7RATCHET(self);
        return 2;
    }
    if (type == 3 || type == 0xB) {
        self->nextState = 0x3A;
    } else if (self->jumpPhase == 0) {
        if (type == 8) {
            self->nextState = 0x3C;
            Copy(&self->pushDirection, direction);
            Normalize(&self->pushDirection);
        } else if (strength != 0) {
            self->nextState = 0x12;
        }
    } else if (strength != 0) {
        self->nextState = 0x13;
    }
    RATCHET_ChangeStates__FP7RATCHET(self);
    return 2;
}
