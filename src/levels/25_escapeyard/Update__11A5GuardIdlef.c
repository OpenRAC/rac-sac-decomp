/* Update__11A5GuardIdlef -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When the current idle animation has finished, blends to one of the guard's
 * three idle animations, picked at random.
 */

typedef struct Moby Moby;

typedef struct GuardContent {
    char pad_00[0x10];
    Moby *moby;             /* 0x10 */
} GuardContent;

typedef struct A5GuardIdle {
    int unk_00;
    GuardContent *content;  /* 0x04 */
} A5GuardIdle;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_BlendMobyAnimRandStart__FP4MobyUifbT3f(Moby *moby, unsigned int anim,
                                                        float blend, int arg3, int arg4,
                                                        float arg5);
extern int rand(void);

void Update__11A5GuardIdlef(A5GuardIdle *self, float dt)
{
    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->content->moby, 1)) {
        switch (rand() % 3) {
        case 0:
            MOBY_BlendMobyAnimRandStart__FP4MobyUifbT3f(self->content->moby, 0, 0.125f, 0, 1, 0.0f);
            break;
        case 1:
            MOBY_BlendMobyAnimRandStart__FP4MobyUifbT3f(self->content->moby, 6, 0.125f, 0, 1, 0.0f);
            break;
        case 2:
            MOBY_BlendMobyAnimRandStart__FP4MobyUifbT3f(self->content->moby, 7, 0.125f, 0, 1, 0.0f);
            break;
        }
    }
}
