/* PlasmaWhip_Init__FP4Moby -- 568 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a plasma whip moby: installs its callbacks, resets its state and
 * oscillators, starts the idle sound and shows the whip help messages.
 */

typedef struct Moby Moby;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct GadgetData {
    char pad_00[0x5C];
    unsigned int level;             /* 0x5C */
    int field_60;                   /* 0x60 */
} GadgetData;

typedef struct PlasmaWhipOscillator {
    char pad_00[0x20];
} PlasmaWhipOscillator;

typedef struct PLAYER {
    char pad_000[0x340];
    void (*jumpFire)(struct PLAYER *player, Moby *moby, unsigned int *arg); /* 0x340 */
} PLAYER;

typedef struct WhipState {
    PLAYER *player;                 /* 0x000 */
    unsigned int flag0 : 1;         /* 0x004 */
    unsigned int flag1 : 1;
    unsigned int resetPoints : 1;
    unsigned int flag3 : 1;
    unsigned int upgraded : 1;
    unsigned int flagRest : 27;
    char pad_008[0x21C];
    int field_224;                  /* 0x224 */
    char pad_228[0xC8];
    PlasmaWhipOscillator osc[18];   /* 0x2F0 */
    char pad_530[4];
    int field_534;                  /* 0x534 */
    float waveTime;                 /* 0x538 */
    int sound;                      /* 0x53C */
    unsigned char mode;             /* 0x540 */
} WhipState;

typedef struct MobyAnim {
    char pad_00[0xB0];
    void (*postAnim)(Moby *moby);   /* 0xB0 */
    void (*modifyJoints)(Moby *moby); /* 0xB4 */
} MobyAnim;

struct Moby {
    char pad_00[0x48];
    MobyAnim *anim;                 /* 0x48 */
    char pad_4C[0xC];
    WhipState *state;               /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0xC];
    unsigned short drawFlags;       /* 0x74 */
};

extern PLAYER *g_pActivePlayer;
extern int G_invalidSoundHandle;
extern SOUND_ASSET_HANDLE D_L03_003DA720[];
extern const char D_L03_002D2030[];
extern const char D_L03_002D2040[];
extern const char D_L03_002D2058[];

extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern unsigned int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SOUND_ASSET_HANDLE *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group, int flag);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern int HUDHELP_IsHelpShowingWith__Fi(int id);
extern void PlasmaWhip_JumpFire__FP6PLAYERP4MobyPUi(PLAYER *player, Moby *moby, unsigned int *arg);
extern void PlasmaWhip_PostAnimCB__FP4Moby(Moby *moby);
extern void PlasmaWhip_ModifyJointsCB__FP4Moby(Moby *moby);
extern void PlasmaWhipOscillator_Reset__FP20PlasmaWhipOscillator(PlasmaWhipOscillator *osc);

#define SHOW_HELP(text, id) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 1, 0); \
    } while (0)

static __inline__ const SOUND_ASSET_HANDLE *GetSound(int index)
{
    return &D_L03_003DA720[index];
}

int PlasmaWhip_Init__FP4Moby(Moby *self)
{
    WhipState *state = self->state;
    PLAYER *player = g_pActivePlayer;
    GadgetData *data = GADGET_GetData__FUi(7);
    int i;

    state->field_224 = 0;
    state->flag0 = 0;
    player->jumpFire = PlasmaWhip_JumpFire__FP6PLAYERP4MobyPUi;
    self->anim->postAnim = PlasmaWhip_PostAnimCB__FP4Moby;
    self->anim->modifyJoints = PlasmaWhip_ModifyJointsCB__FP4Moby;
    state->resetPoints = 1;
    state->flag3 = 0;
    state->waveTime = -1.0f;
    state->field_534 = 0;
    state->mode = data->field_60 != 0 ? 0 : 3;
    state->upgraded = data->level >= 3;
    if (data->field_60 != 0)
        state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, GetSound(state->upgraded ? 2 : 1), 1.0f, 1.0f, 1, 1.0f, 0, 0);
    else
        state->sound = G_invalidSoundHandle;
    MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, 1, 0);
    for (i = 0; i < 18; i++)
        PlasmaWhipOscillator_Reset__FP20PlasmaWhipOscillator(&state->osc[i]);
    self->flags |= 0x40000;
    SHOW_HELP(D_L03_002D2030, -0x56);
    if (HUDHELP_IsHelpShowingWith__Fi(-0x56) == 0) {
        if (GADGET_IsModInstalled__FUiUi(7, 0x10) != 0)
            SHOW_HELP(D_L03_002D2040, -0x58);
        if (HUDHELP_IsHelpShowingWith__Fi(-0x57) == 0) {
            if (GADGET_IsModInstalled__FUiUi(7, 0x11) != 0)
                SHOW_HELP(D_L03_002D2058, -0x57);
        }
    }
    return 1;
}
