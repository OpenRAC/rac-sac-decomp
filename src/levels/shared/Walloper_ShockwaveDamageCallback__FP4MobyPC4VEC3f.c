/* Walloper_ShockwaveDamageCallback__FP4MobyPC4VEC3f -- 548 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages the enemies the shock wave of the weapon has reached, then deflects
 * every projectile inside it towards the weapon, or back the way it came when
 * it is right above or below. The count of projectiles is tested twice before
 * the loop. The height of the direction is first computed and then overwritten
 * with zero.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;
typedef struct PLAYER PLAYER;
typedef struct Moby Moby;

typedef struct ProjectileVTable {
    char pad_00[8];
    short deflectDelta;                     /* 0x08 */
    short deflectIndex;
    void (*deflect)(void *self, Moby *moby, const VEC3 *direction, int a, int b); /* 0x0C */
} ProjectileVTable;

typedef struct Projectile {
    int field_00;
    const ProjectileVTable *vtable;         /* 0x04 */
} Projectile;

typedef struct MobyClass {
    char pad_00[0x3C];
    unsigned int flags;                     /* 0x3C */
} MobyClass;

typedef struct MobyType {
    char pad_00[0x10];
    const MobyClass *info;                  /* 0x10 */
} MobyType;

typedef struct WalloperState {
    PLAYER *player;                         /* 0x00 */
} WalloperState;

struct Moby {
    VEC4 row[3];                            /* 0x00 */
    VEC4 pos;                               /* 0x30 */
    const MobyType *type;                   /* 0x40 */
    char pad_44[0x14];
    void *state;                            /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
};

typedef struct GadgetData {
    char pad_00[0x5C];
    int level;                              /* 0x5C */
} GadgetData;

extern float sqrtf(float x);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern void Walloper_DamageEnemies__FP4MobyPC4VEC3f17WEAPSTAT_DamageIDP6PLAYERb(Moby *moby, const VEC3 *pos, float radius, int damage, PLAYER *player, int push);
extern unsigned int PROJECTILE_FindProjectilesInSphere__FPP4MobyUiPC4VEC3fP4Moby(Moby **found, unsigned int limit, const VEC3 *pos, float radius, Moby *ignored);

static __inline__ Projectile *GetProjectile(Moby *moby)
{
    Projectile *projectile = 0;

    if (moby->type->info->flags & 0x8000) {
        projectile = moby->state;
    }
    return projectile;
}

static __inline__ void Subtract(VEC3 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Negate(VEC3 *out, const VEC4 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

/* Gives the vector unit length; fails when it is nearly zero. */
static __inline__ unsigned char Normalize(VEC3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length, scale;

    if (square < 9.53674316e-07f) {
        return 0;
    }
    length = sqrtf(square);
    scale = 1.0f / length;
    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
    return 1;
}

void Walloper_ShockwaveDamageCallback__FP4MobyPC4VEC3f(Moby *moby, const VEC3 *pos, float radius)
{
    if ((moby->flags & 7) == 1) {
        Moby *found[32];
        int damage = GADGET_GetData__FUi(6)->level + 0x61;
        unsigned int count, i;

        Walloper_DamageEnemies__FP4MobyPC4VEC3f17WEAPSTAT_DamageIDP6PLAYERb(moby, pos, radius, damage, ((WalloperState *)moby->state)->player, 1);
        count = PROJECTILE_FindProjectilesInSphere__FPP4MobyUiPC4VEC3fP4Moby(found, 32, pos, radius, 0);
        if (count != 0) {
            for (i = 0; i < count; i++) {
                Moby *hit = found[i];
                Projectile *projectile = GetProjectile(hit);

                if (projectile != 0) {
                    VEC3 direction;

                    Subtract(&direction, &moby->pos, &hit->pos);
                    direction.y = 0.0f;
                    if (!Normalize(&direction)) {
                        Negate(&direction, &hit->row[2]);
                    }
                    projectile->vtable->deflect((char *)projectile + projectile->vtable->deflectDelta, hit, &direction, 0, 0);
                }
            }
        }
    }
}
