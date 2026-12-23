/* Level08TurretBullet_Update__FP4Mobyf -- 488 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the turret's bullet along its path. A hit damages the moby in the
 * way, sparks and removes the bullet, which also ends at its maximum range.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby Moby;

typedef int (*HitFn)(Moby *self, float damage, int type, int strength, const VEC3 *pos,
                     const VEC3 *dir, Moby *attacker);

typedef struct MobyType {
    char pad_00[0x20];
    HitFn hit;                      /* 0x20 */
} MobyType;

typedef struct BulletState {
    Moby *owner;                    /* 0x00 */
    float speed;                    /* 0x04 */
    VEC3 velocity;                  /* 0x08 */
    float range;                    /* 0x14 */
    float distance;                 /* 0x18 */
} BulletState;

struct Moby {
    char pad_00[0x20];
    VEC3 forward;                   /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    BulletState *state;             /* 0x58 */
};

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    char pad_0C[4];
    Moby *moby;                     /* 0x10 */
    int type;                       /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

extern int G_levelId;

extern int MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(float *hit, CollSurfaceInfo *info, const VEC3 *from, const VEC3 *dir, float length, int a, int b, const Moby *ignore, unsigned int c, unsigned int d);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int a, unsigned int b, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackType__FUiUiUib(unsigned int a, unsigned int b, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackStrength__FUiUiUib(unsigned int a, unsigned int b, unsigned int level, int replay);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void Level08TurretBullet_EmitSpark__FP4Moby(Moby *self);
extern void Level08TurretBullet_DrawBullet__FP4Moby(Moby *self);

static __inline__ void AddVec3(VEC3 *v, const VEC3 *d)
{
    v->x += d->x;
    v->y += d->y;
    v->z += d->z;
}

void Level08TurretBullet_Update__FP4Mobyf(Moby *self, float dt)
{
    BulletState *state = self->state;
    CollSurfaceInfo info;
    float hitTime;
    float speed = state->speed;
    unsigned char hit;

    hit = MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(&hitTime, &info, &self->pos, &self->forward, speed, 0x28, 0, 0, 0, 0);
    if (hit) {
        if (info.type == 2 && info.moby != state->owner) {
            MobyType *type = info.moby->type;

            if (type->hit != 0) {
                float damage = ENEMYSTATS_GetAttackDamage__FUiUiUib(0xC62424EA, 0x73079448, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
                int damageType = ENEMYSTATS_GetAttackType__FUiUiUib(0xC62424EA, 0x73079448, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
                int strength = ENEMYSTATS_GetAttackStrength__FUiUiUib(0xC62424EA, 0x73079448, G_levelId, GLOBALVARS_IsInReplayMode__Fv());

                type->hit(info.moby, damage, damageType, strength, &self->pos, &self->forward, self);
            }
        }
        Level08TurretBullet_EmitSpark__FP4Moby(self);
        Level08TurretBullet_DrawBullet__FP4Moby(self);
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    } else {
        state->distance += state->speed;
        if (state->distance >= state->range)
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        AddVec3(&self->pos, &state->velocity);
        Level08TurretBullet_DrawBullet__FP4Moby(self);
    }
}
