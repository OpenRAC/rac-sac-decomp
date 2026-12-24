/* HoloDisguise_Init__FP4Moby -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the holo disguise, installs its animation callbacks and, on the first
 * initialisation, lets its help text be shown again.
 */

typedef struct Moby Moby;

typedef struct DisguiseState {
    void *info;                    /* 0x00 */
    int field_04;
    float timeLeft;                /* 0x08 */
    int sound;                     /* 0x0C */
    void *effects;                 /* 0x10 */
} DisguiseState;

typedef struct MobySub {
    char pad_00[0xB0];
    void (*postAnim)(Moby *moby);      /* 0xB0 */
    void (*modifyJoints)(Moby *moby);  /* 0xB4 */
} MobySub;

struct Moby {
    char pad_00[0x48];
    MobySub *sub;                  /* 0x48 */
    char pad_4C[0xC];
    DisguiseState *state;          /* 0x58 */
    char pad_5C[8];
    unsigned int flags;            /* 0x64 */
};

typedef struct SoundHandle {
    int value;
} SoundHandle;

extern SoundHandle G_invalidSoundHandle;
extern unsigned char g_moby_firstInit;

extern void HoloDisguise_PostAnimCallback__FP4Moby(Moby *moby);
extern void HoloDisguise_ModifyJointsCallback__FP4Moby(Moby *moby);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);

int HoloDisguise_Init__FP4Moby(Moby *self)
{
    DisguiseState *state = self->state;

    state->info = 0;
    self->sub->postAnim = HoloDisguise_PostAnimCallback__FP4Moby;
    state->timeLeft = 120.0f;
    state->sound = G_invalidSoundHandle.value;
    state->effects = 0;
    self->sub->modifyJoints = HoloDisguise_ModifyJointsCallback__FP4Moby;
    if (g_moby_firstInit) {
        HUDHELP_ForgetHelpWasShown__Fi(-0x17F);
    }
    self->flags |= 0x2000000;
    return 1;
}
