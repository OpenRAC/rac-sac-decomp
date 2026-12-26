/* Update__24HenchbotHighStakes_Deathf -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Steps the launch of the dying henchbot; when its animation has ended, plays
 * the death sound, blows the henchbot up and destroys it.
 * The result of creating the sound event is not used.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct LaunchAnims {
    unsigned char b0, b1, b2, b3;
} LaunchAnims;

typedef struct Launch Launch;

typedef struct DeathVars {
    char pad_00[0x30];
    char launch[1];                 /* 0x30 */
} DeathVars;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 position;                  /* 0x30 */
    char pad_3C[0xA];
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    DeathVars *vars;                /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} State;

typedef struct SoundParams {
    float unk_00;
    float unk_04;
    float unk_08;
    float unk_0C;
    unsigned int sound;             /* 0x10 */
    unsigned char unk_14;
} SoundParams;

extern LaunchAnims D_L15_002982E8;
extern SoundParams D_L15_00298348;
extern int Launch_AnimUpdate__FP6LaunchP4MobyfPUcG11LaunchAnims(Launch *launch, Moby *moby, float speed, unsigned char *phase, LaunchAnims anims);
struct AudioEvent;
extern struct AudioEvent *AudioEvent_Create__FffffPC4VEC3Uib(float a, float b, float c, float d, const VEC3 *position, unsigned int sound, int flag);
extern void HenchbotShared_Explode__FP4Moby(Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);

/* Steps the launch and its animations; tells when the last one has ended. */
static __inline__ int StepLaunch(Launch *launch, Moby *moby, unsigned char *phase, LaunchAnims anims)
{
    return Launch_AnimUpdate__FP6LaunchP4MobyfPUcG11LaunchAnims(launch, moby, 0.4f, phase, anims);
}

void Update__24HenchbotHighStakes_Deathf(State *self, float dt)
{
    Moby *moby = self->machine->moby;

    if (StepLaunch((Launch *)moby->vars->launch, moby, &moby->phase, D_L15_002982E8)) {
        AudioEvent_Create__FffffPC4VEC3Uib(D_L15_00298348.unk_00, D_L15_00298348.unk_04,
                                           D_L15_00298348.unk_08, D_L15_00298348.unk_0C,
                                           &moby->position, D_L15_00298348.sound,
                                           D_L15_00298348.unk_14);
        HenchbotShared_Explode__FP4Moby(moby);
        MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
    }
}
