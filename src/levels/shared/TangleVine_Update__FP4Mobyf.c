/* TangleVine_Update__FP4Mobyf -- 316 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forgets a target that is being removed, then runs the vine: grow and grab
 * the target, hold it, or play the end animation and disappear.
 */

typedef struct Moby Moby;

typedef struct {
    Moby *target;           /* 0x00 */
} TangleVineState;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;     /* 0x45 */
    char pad_46[0x12];
    TangleVineState *state; /* 0x58 */
    char pad_5C[8];
    unsigned int flags;     /* 0x64 */
};

extern void TangleVine_UpdateMatrix__FP4Moby(Moby *self);
extern int TangleVine_CurrentTargetCanBeEaten__FP4Moby(Moby *self);
extern int TangleVineTrap_Spawn__FP4MobyT0(Moby *self, Moby *target);
extern void TangleVine_Die__FP4Moby(Moby *self);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void MOBY_BlendMobyAnimRandStart__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a3, int a4, float start);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void TangleVine_Update__FP4Mobyf(Moby *self, float dt)
{
    TangleVineState *state = self->state;

    if (state->target != 0 && (state->target->flags & 6)) {
        state->target = 0;
    }
    switch (self->mode) {
    case 0:
        TangleVine_UpdateMatrix__FP4Moby(self);
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
            if (state->target != 0 && TangleVine_CurrentTargetCanBeEaten__FP4Moby(self)
                && TangleVineTrap_Spawn__FP4MobyT0(self, state->target)) {
                self->mode = 1;
                MOBY_BlendMobyAnimRandStart__FP4MobyUifbT3f(self, 1, 0.125f, 0, 1, 0.0f);
            } else {
                TangleVine_Die__FP4Moby(self);
            }
        }
        break;
    case 1:
        TangleVine_UpdateMatrix__FP4Moby(self);
        break;
    case 2:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
        break;
    }
}
