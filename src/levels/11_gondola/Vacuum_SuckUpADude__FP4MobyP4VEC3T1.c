/* Vacuum_SuckUpADude__FP4MobyP4VEC3T1 -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Auto-aims at up to fifteen mobys and sucks up the first one that the cannon
 * manager accepts.
 */
typedef struct Moby Moby;
typedef struct VEC3 VEC3;
typedef struct MATRIX4 MATRIX4;
typedef struct PLAYER PLAYER;
typedef struct PLAYER_AutoAimConfig PLAYER_AutoAimConfig;

typedef struct {
    PLAYER *player;  /* 0x0 */
    Moby *target;    /* 0x4 */
} VacuumCtx;

extern unsigned int GADGET_GetCurrentPowerLevel__FUi(unsigned int gadget);
extern MATRIX4 *PLAYER_GetAimMatrix__FP6PLAYER(PLAYER *player);
extern unsigned int PLAYER_AutoAim__FP6PLAYERiPP4MobyP4VEC3PC7MATRIX4PC4VEC3fbPC20PLAYER_AutoAimConfig(
    PLAYER *player, int max, Moby **list, VEC3 *a, const MATRIX4 *m, const VEC3 *b,
    float range, int flag, const PLAYER_AutoAimConfig *cfg);
extern int SuckCannonManager_IsSuckable__FP4MobyT0(Moby *a, Moby *b);
extern void Vacuum_SuckMoby__FP4MobyT0(Moby *self, Moby *target);
extern PLAYER_AutoAimConfig D_L11_002C7890;

void Vacuum_SuckUpADude__FP4MobyP4VEC3T1(Moby *self, VEC3 *a, VEC3 *b)
{
    Moby *list[15];
    VacuumCtx *ctx;
    unsigned int n;
    unsigned int i;

    ctx = *(VacuumCtx **)((char *)self + 0x58);
    GADGET_GetCurrentPowerLevel__FUi(20);
    n = PLAYER_AutoAim__FP6PLAYERiPP4MobyP4VEC3PC7MATRIX4PC4VEC3fbPC20PLAYER_AutoAimConfig(
        ctx->player, 15, list, b, PLAYER_GetAimMatrix__FP6PLAYER(ctx->player), a,
        10.0f, 0, &D_L11_002C7890);
    for (i = 0; i < n; i++) {
        if (SuckCannonManager_IsSuckable__FP4MobyT0(ctx->target, list[i])) {
            Vacuum_SuckMoby__FP4MobyT0(self, list[i]);
            return;
        }
    }
}
