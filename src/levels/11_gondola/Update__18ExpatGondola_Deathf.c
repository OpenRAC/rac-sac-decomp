/* Update__18ExpatGondola_Deathf -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows the enemy up when it is to explode or its animation is done, otherwise
 * moves it along its launch until that ends.
 */

typedef struct Launch {
    int unk_00;
    int unk_04;
    int unk_08;
} Launch;

typedef struct ExpatGondolaContent {
    char pad_00[0x3C];
    Launch launch;                  /* 0x3C */
} ExpatGondolaContent;

typedef struct MATRIX4 {
    float row[4][4];
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    ExpatGondolaContent *content;   /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ExpatGondola_Death {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
    int unk_08;
    unsigned char exploding;        /* 0x0C */
} ExpatGondola_Death;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void ExpatShared_BlowUp__FP4Mobyb(Moby *moby, int variant);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int Launch_Update__FP6LaunchP7MATRIX4f(Launch *launch, MATRIX4 *matrix, float unk_2);

static __inline__ void StopLaunch(Launch *launch)
{
    launch->unk_00 = 0;
    launch->unk_04 = 0;
    launch->unk_08 = 0;
}

void Update__18ExpatGondola_Deathf(ExpatGondola_Death *self, float dt)
{
    Moby *moby = self->machine->moby;
    ExpatGondolaContent *content = moby->content;

    if (self->exploding || MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
        ExpatShared_BlowUp__FP4Mobyb(moby, 1);
        MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
    } else if (Launch_Update__FP6LaunchP7MATRIX4f(&content->launch, &moby->matrix, 0.6f)) {
        StopLaunch(&content->launch);
    }
}
