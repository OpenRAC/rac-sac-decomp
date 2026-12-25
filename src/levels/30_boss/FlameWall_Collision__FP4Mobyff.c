/* FlameWall_Collision__FP4Mobyff -- 320 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages the player when he stands low enough inside the burning arc, and hits
 * each active one of the four crates of the boss arena that the arc reaches.
 * The results of both damage calls are dropped.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct Moby Moby;

typedef int (*HitFn)(float damage, Moby *target, int a, int b, VEC4 *pos, VEC4 *dir, Moby *source);

typedef struct MobyType {
    char pad_00[0x20];
    HitFn hit;                              /* 0x20 */
} MobyType;

struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC3 pos;                               /* 0x30 */
    float posW;
    MobyType *type;                         /* 0x40 */
    char pad_44[0x20];
    unsigned int flags;                     /* 0x64 */
};

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;

extern int FlameWall_InFlame__FP4MobyP4VEC4PC4VEC3ff(Moby *self, VEC4 *center, const VEC3 *point, float radius, float angle);
extern void FinalBossFightController_DamageClankVOUpdate__Fv(void);
extern int ENEMYSTATS_DamageTarget__FUiUiUiP4VEC4T3P4Moby(unsigned int target, unsigned int enemy, unsigned int attack, VEC4 *pos, VEC4 *dir, Moby *source);
extern Moby **FinalBossFightController_GetCrateList__Fv(void);

void FlameWall_Collision__FP4Mobyff(Moby *self, float radius, float angle)
{
    const VEC3 *playerPos = &g_pActivePlayer->pos;
    VEC4 center;
    Moby **crates;
    int i;

    if (playerPos->y < self->pos.y + 2.4f && FlameWall_InFlame__FP4MobyP4VEC4PC4VEC3ff(self, &center, playerPos, radius, angle)) {
        FinalBossFightController_DamageClankVOUpdate__Fv();
        ENEMYSTATS_DamageTarget__FUiUiUiP4VEC4T3P4Moby(0, 0x88D45F7B, 0xF03ED499, &center, &self->forward, self);
    }
    crates = FinalBossFightController_GetCrateList__Fv();
    for (i = 0; i < 4; i++) {
        Moby *crate = crates[i];

        if ((crate->flags & 7) == 1 && FlameWall_InFlame__FP4MobyP4VEC4PC4VEC3ff(self, &center, &crate->pos, radius, angle))
            crate->type->hit(1.0f, crate, 17, 1, &center, &self->forward, self);
    }
}
