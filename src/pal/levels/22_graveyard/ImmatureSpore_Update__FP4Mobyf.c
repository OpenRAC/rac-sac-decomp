/* ImmatureSpore_Update__FP4Mobyf -- 1004 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the immature spore: bursts at the end of its swelling animation and hurts
 * every object around it, waits, grows back, then returns to one of its idle animations.
 * Phase 0, the idle one, is tested for although there is nothing to do in it.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct Moby Moby;

typedef struct MobyType {
    char pad_00[0x20];
    void (*hit)(Moby *self, float amount, int type, int strength, const VEC3 *pos, const VEC3 *dir, Moby *source); /* 0x20 */
} MobyType;

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} MobyAnim;

typedef struct ImmatureSporeState {
    char pad_00[0xC];
    VEC3 center;                    /* 0x0C */
} ImmatureSporeState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x4];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x2];
    unsigned char phase;            /* 0x46 */
    char pad_47[0x1];
    MobyAnim *anim;                 /* 0x48 */
    char pad_4C[0xC];
    ImmatureSporeState *state;      /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
};

extern int G_levelId;

extern int rand(void);
extern float sqrtf(float x);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
    Moby **out, int max, const VEC3 *pos, float radius, int formFlags, int typeFlags, int ignoreFlags, int category);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackType__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackStrength__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);
extern void MOBY_BlendMobyAnimRandStart__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float c);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSquared < 9.5367431640625e-07f)) {
        float length = sqrtf(lengthSquared);
        float scale =
            1.0f / length;

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

void ImmatureSpore_Update__FP4Mobyf(Moby *self, float dt)
{
    ImmatureSporeState *state = self->state;

    switch (self->phase) {
    case 0:
        break;
    case 1: {
        float time = MOBY_GetMobyAnimTime__FPC4Moby(self);

        if (time >= 30.0f * (1.0f / 25.0f) - 0.001f && time <= 30.0f * (1.0f / 25.0f) + 0.001f) {
            Moby *hits[12];
            int count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
                hits, 12, &state->center, 4.0f, 0x29, 1, 0xAE3E, 1);
            int i;

            for (i = 0; i < count; i++) {
                if (hits[i] != self && hits[i]->type->hit) {
                    VEC3 dir;
                    MobyType *type;
                    float damage;
                    int damageType;
                    int strength;

                    Subtract(&dir, &hits[i]->pos, &self->pos);
                    Normalize(&dir);
                    type = hits[i]->type;
                    damage = ENEMYSTATS_GetAttackDamage__FUiUiUib(0x6FE027BD, 0xBFE60310, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
                    damageType = ENEMYSTATS_GetAttackType__FUiUiUib(0x6FE027BD, 0xBFE60310, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
                    strength = ENEMYSTATS_GetAttackStrength__FUiUiUib(0x6FE027BD, 0xBFE60310, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
                    type->hit(hits[i], damage, damageType, strength, &self->pos, &dir, self);
                }
            }
            FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(5, &state->center);
            FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(8, &state->center);
        }
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
            self->phase = 2;
            self->timer = 1.5f;
        }
        break;
    }
    case 2:
        self->timer -= dt;
        if (self->timer <= 0.0f) {
            self->phase = 3;
            MOBY_SnapMobyAnim__FP4MobyUif(self, 5, 0.0f);
            self->anim->speed = 0.75f;
        }
        break;
    case 3:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
            float chance = (float)rand() * 4.65661287e-10f;

            if (chance <= 0.33f) {
                MOBY_BlendMobyAnimRandStart__FP4MobyUifbT3f(self, 0, 0.75f, 0, 1, 0.0f);
            } else if (chance <= 0.67f) {
                MOBY_BlendMobyAnimRandStart__FP4MobyUifbT3f(self, 1, 0.75f, 0, 1, 0.0f);
            } else {
                MOBY_BlendMobyAnimRandStart__FP4MobyUifbT3f(self, 2, 0.75f, 0, 1, 0.0f);
            }
            self->phase = 0;
        }
        break;
    }
}
