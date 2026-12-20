/* Vacuum_SuckUpADude__FP4MobyP4VEC3T1 -- 212 bytes. LEVEL11.REL 0x124CB8 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x51; 2 of 53 words differ.
 * Frame, saved registers, calls and loop all match. The only difference is
 * the order of the two register moves that set up the final arguments to
 * the auto-aim call: retail moves the sixth-slot argument first and the
 * fourth-slot one second, and the attempt does the reverse. Instruction
 * scheduling order class.
 *
 * Auto-aims for up to fifteen candidate mobys, then walks the returned list
 * and sucks up the first one the cannon manager reports as suckable.
 *
 * Reopen by hoisting the aim-matrix call result into a local before the
 * auto-aim call, which changes where the argument moves are emitted
 * relative to that call. The two vector parameters must stay in their
 * current argument positions, since swapping them would change behavior.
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
    Moby **p;

    ctx = *(VacuumCtx **)((char *)self + 0x58);
    GADGET_GetCurrentPowerLevel__FUi(20);
    n = PLAYER_AutoAim__FP6PLAYERiPP4MobyP4VEC3PC7MATRIX4PC4VEC3fbPC20PLAYER_AutoAimConfig(
        ctx->player, 15, list, b, PLAYER_GetAimMatrix__FP6PLAYER(ctx->player), a,
        10.0f, 0, &D_L11_002C7890);
    p = list;
    for (i = 0; i < n; i++) {
        if (SuckCannonManager_IsSuckable__FP4MobyT0(ctx->target, *p)) {
            Vacuum_SuckMoby__FP4MobyT0(self, *p);
            return;
        }
        p++;
    }
}
