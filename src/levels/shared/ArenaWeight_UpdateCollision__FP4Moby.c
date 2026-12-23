/* ArenaWeight_UpdateCollision__FP4Moby -- 308 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests the weight against the world and damages the moby it touches. Tells
 * whether the weight has hit something that stops it.
 */

typedef unsigned int u32;

typedef struct Moby Moby;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct MobyType {
    char pad_00[0x20];
    int (*damage)(Moby *moby, float amount, int type, int strength, const VEC3 *pos, const VEC3 *dir, Moby *source); /* 0x20 */
    char pad_24[0xC];
    u32 id;                                 /* 0x30 */
} MobyType;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[4];
    MobyType *type;                         /* 0x40 */
};

typedef struct CollSurfaceInfo {
    VEC3 normal;                            /* 0x00 */
    int field_0C;                           /* 0x0C */
    Moby *moby;                             /* 0x10 */
    int type;                               /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

extern int G_levelId;
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(u32 enemy, u32 attack, u32 level, int replay);
extern int MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(
    VEC3 *p0, VEC3 *p1, VEC3 *p2, VEC3 *p3, float *depth, CollSurfaceInfo *info, const VEC3 *centre,
    float radius, int a, int b, int c, u32 d, int e);

int ArenaWeight_UpdateCollision__FP4Moby(Moby *self)
{
    VEC3 normal;
    VEC3 point;
    VEC3 push;
    VEC3 velocity;
    CollSurfaceInfo info;
    float depth;

    if (MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(
            &point, &normal, &push, &velocity, &depth, &info, &self->pos, 0.65f, 0x28, 0, 0, 0, 1)) {
        if (info.type == 2) {
            Moby *moby = info.moby;
            MobyType *type = moby->type;

            if (type->id == 0xE3F4C0C6) {
                return 0;
            }
            if (moby != self && type->damage != 0) {
                float damage = ENEMYSTATS_GetAttackDamage__FUiUiUib(0xCD39FA88, 0xCD39FA88, G_levelId,
                                                                    GLOBALVARS_IsInReplayMode__Fv());

                type->damage(moby, damage, 1, 1, &self->pos, 0, self);
            }
            if (moby->type->id == 0xCD39FA88) {
                return 0;
            }
        }
        return 1;
    }
    return 0;
}
