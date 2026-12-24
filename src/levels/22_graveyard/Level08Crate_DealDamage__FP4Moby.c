/* Level08Crate_DealDamage__FP4Moby -- 696 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hits everything around the falling crate. One kind of enemy takes the damage
 * of the crate's attack, every other breakable object is destroyed.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby Moby;

typedef void (*HitFn)(Moby *moby, float damage, int type, int strength, const VEC3 *pos, const VEC3 *dir, Moby *source);

typedef struct MobyType {
    char pad_00[0x20];
    HitFn hit;                      /* 0x20 */
    char pad_24[0xC];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct CrateParams {
    char pad_00[0x10];
    unsigned char small;            /* 0x10 */
} CrateParams;

struct Moby {
    char pad_00[0x20];
    VEC3 forward;                   /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x10];
    CrateParams *params;            /* 0x54 */
    char pad_58[0xC];
    unsigned int flags;             /* 0x64 */
};

extern int G_levelId;

extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max, const VEC3 *pos, float range, int formFlags, int typeFlags, int ignoreFlags, int category);
extern float sqrtf(float x);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackType__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackStrength__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Negate(VEC3 *out, const VEC3 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

static __inline__ float Normalize(VEC3 *out, const VEC3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (square < 9.53674316e-07f)
        return 0.0f;
    length = sqrtf(square);
    scale = 1.0f / length;
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
    return length;
}

void Level08Crate_DealDamage__FP4Moby(Moby *self)
{
    Moby *hits[12];
    VEC3 dir;
    int count;
    int i;
    float range = 3.0f;

    if (self->params->small)
        range = 1.5f;
    count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(hits, 12, &self->pos, range, 0x29, 1, 0xAE3E, 1);
    for (i = 0; i < count; i++) {
        MobyType *type;

        if (hits[i] == self)
            continue;
        Subtract(&dir, &hits[i]->pos, &self->pos);
        if (Normalize(&dir, &dir) < 9.53674316e-07f)
            Negate(&dir, &hits[i]->forward);
        type = hits[i]->type;
        if (type->id == 0x9B5CFBD6) {
            float damage = ENEMYSTATS_GetAttackDamage__FUiUiUib(0x20BAE1CC, 0xFB02D606, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
            int damageType = ENEMYSTATS_GetAttackType__FUiUiUib(0x20BAE1CC, 0xFB02D606, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
            int strength = ENEMYSTATS_GetAttackStrength__FUiUiUib(0x20BAE1CC, 0xFB02D606, G_levelId, GLOBALVARS_IsInReplayMode__Fv());

            type->hit(hits[i], damage, damageType, strength, &self->pos, &dir, self);
        } else if (type->hit != 0) {
            hits[i]->flags |= 8;
            MOBY_DestroyMoby__FP4MobybN21(hits[i], 1, 1, 1);
        }
    }
}
