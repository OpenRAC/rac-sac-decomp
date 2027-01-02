/* GCP_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 856 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Takes damage as the giant player. In the giant duel level blows are counted
 * until the player is stunned; elsewhere they lower the health and may kill. The
 * strongest blows knock the player back. Returns 0 when the blow had no effect,
 * 1 when the player is already dead, 2 when it landed and 3 when it killed.
 * In the duel level the state is asked for a second time, and the first answer is
 * not used there.
 */

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
} Moby;

typedef struct HurtState {
    char pad_00[0x4];
    unsigned int lastFrame;         /* 0x04 */
    unsigned int count;             /* 0x08 */
} HurtState;

typedef struct KnockbackState {
    char pad_00[0x4];
    VEC3 direction;                 /* 0x04 */
} KnockbackState;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x274 - 0x264];
    float shownHealth;              /* 0x274 */
    char pad_278[0xADC - 0x278];
    float health;                   /* 0xADC */
    float invulnerable;             /* 0xAE0 */
    char pad_AE4[0xAF0 - 0xAE4];
    int stateId;                    /* 0xAF0 */
    char pad_AF4[0xB10 - 0xAF4];
    KnockbackState *knockback;      /* 0xB10 */
    char pad_B14[0xB28 - 0xB14];
    HurtState *stunned;             /* 0xB28 */
} PLAYER;

typedef struct LevelId {
    int value;
} LevelId;

extern LevelId G_levelId;
extern unsigned char D_L05_002032DC;
extern unsigned int g_frameCount;
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern void HUD_ShowHealth__Fi(int frames);
extern int GCP_GetState__FP16GiantClankPlayer(PLAYER *self);
extern void GCP_SetState__FP16GiantClankPlayer11GCP_StateID(PLAYER *self, int state);
extern void GCP_Kill__FP6PLAYER13PLR_KILL_TYPE(PLAYER *self, int killType);
extern void GU_GetDamageDir__FP4VEC3PC7MATRIX4PC4VEC4T2P4Moby(VEC3 *out, const MATRIX4 *matrix, const VEC4 *pos, const VEC4 *direction, Moby *attacker);
extern float sqrtf(float x);

static __inline__ void Normalize(VEC3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 9.53674316e-07f)) {
        float scale = 1.0f / sqrtf(square);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ int CountBlow(PLAYER *self)
{
    HurtState *stunned = self->stunned;
    unsigned int limit;
    float elapsed;

    if (!D_L05_002032DC) {
        return 4;
    }
    if (self->stateId == 12) {
        return 12;
    }
    elapsed = (float)(g_frameCount - stunned->lastFrame);
    limit = GLOBALVARS_IsInReplayMode__Fv() ? 2 : 3;
    if (elapsed < 25.0f) {
        return -1;
    }
    if (elapsed > 125.0f) {
        stunned->count = 1;
    } else {
        stunned->count++;
        if (stunned->count >= limit) {
            stunned->count = 0;
            return 12;
        }
    }
    stunned->lastFrame = g_frameCount;
    self->shownHealth = (float)(limit - stunned->count);
    HUD_ShowHealth__Fi(75);
    return 4;
}

static __inline__ void KnockBack(PLAYER *self, const VEC4 *pos, const VEC4 *direction, Moby *attacker)
{
    KnockbackState *knockback;
    VEC3 away;

    GCP_SetState__FP16GiantClankPlayer11GCP_StateID(self, 6);
    knockback = self->knockback;
    GU_GetDamageDir__FP4VEC3PC7MATRIX4PC4VEC4T2P4Moby(&away, &self->moby->matrix, pos, direction, attacker);
    Normalize(&away);
    CopyVec3(&knockback->direction, &away);
}

int GCP_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(PLAYER *self, float damage, int type, int strength, const VEC4 *pos, const VEC4 *direction, Moby *attacker)
{
    int state = GCP_GetState__FP16GiantClankPlayer(self);

    if (G_levelId.value == 27) {
        int current = GCP_GetState__FP16GiantClankPlayer(self);
        int next;

        if (current == 13 || current == 11) {
            return 0;
        }
        next = CountBlow(self);
        if (~next) {
            if (next == 4 && strength == 3) {
                KnockBack(self, pos, direction, attacker);
            } else if (GCP_GetState__FP16GiantClankPlayer(self) != next) {
                GCP_SetState__FP16GiantClankPlayer11GCP_StateID(self, next);
            }
            return 2;
        }
        return 0;
    } else {
        if (state == 5) {
            return 1;
        }
        if (self->invulnerable > 0.0f) {
            return 0;
        }
        self->health -= damage;
        self->shownHealth = self->health;
        if (self->health <= 0.0f) {
            GCP_Kill__FP6PLAYER13PLR_KILL_TYPE(self, 0);
            return 3;
        }
        if (strength == 3) {
            KnockBack(self, pos, direction, attacker);
        } else if (strength > 0) {
            GCP_SetState__FP16GiantClankPlayer11GCP_StateID(self, 4);
        }
        return 2;
    }
}
