/* ShockRocket_Init__FP4Moby -- 1012 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the shock rocket launcher: its reticles, first-person view, effects
 * and loop sound, and shows the help texts of the installed mods.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct PLAYER PLAYER;
typedef struct Moby Moby;

typedef struct Reticle {
    char pad_00[0x28];
} Reticle;

typedef struct JET_EffectConfig {
    int words[30];
} JET_EffectConfig;

typedef struct FLARE_ClusterConfig {
    char pad_00[0x10];
} FLARE_ClusterConfig;

typedef struct FLARE_Cluster {
    char pad_00[0x30];
} FLARE_Cluster;

typedef struct EffectConfig {
    char pad_00[8];
    FLARE_ClusterConfig flare;      /* 0x08 */
} EffectConfig;

typedef struct AnimSub {
    char pad_00[0xB0];
    void (*postAnim)(Moby *moby);   /* 0xB0 */
} AnimSub;

typedef struct ShockRocketState {
    int numTargets;                 /* 0x000 */
    char pad_04[0xC];
    int unk_10;                     /* 0x010 */
    int unk_14;                     /* 0x014 */
    int unk_18;                     /* 0x018 */
    int unk_1C;                     /* 0x01C */
    Reticle reticles[4];            /* 0x020 */
    unsigned char unk_C0;           /* 0x0C0 */
    char pad_C1[3];
    int unk_C4;                     /* 0x0C4 */
    JET_EffectConfig jets[2];       /* 0x0C8 */
    VEC3 unk_1B8;                   /* 0x1B8 */
    VEC3 unk_1C4;                   /* 0x1C4 */
    FLARE_Cluster flares[2];        /* 0x1D0 */
    int unk_230;                    /* 0x230 */
    int sound;                      /* 0x234 */
} ShockRocketState;

struct Moby {
    char pad_00[0x48];
    AnimSub *sub;                   /* 0x48 */
    char pad_4C[0xC];
    ShockRocketState *state;        /* 0x58 */
    char pad_5C[0x18];
    unsigned short drawFlags;       /* 0x74 */
};

/* The active player, read again on every use. */
typedef struct ActivePlayer {
    PLAYER *player;                 /* 0x00 */
} ActivePlayer;

extern ActivePlayer g_pActivePlayer;
extern char g_reticleDefaultParams[];
extern const VEC3 D_L03_002D83F8;
extern const VEC3 D_L03_002D8348;
extern JET_EffectConfig D_L03_003DAB48;
extern EffectConfig D_L03_003DAAA8;
extern SOUND_ASSET_HANDLE D_L03_003DABC8;

extern void Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(
    Reticle *reticle, int type, unsigned int a, unsigned int b, const void *params);
extern void FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(PLAYER *player, const VEC3 *a, const VEC3 *b,
                                                       float f0, float f1, float f2, int flag);
extern void WEAPON_GetGroupMask__FRUsUii(unsigned short *mask, unsigned int group, int id);
extern void ShockRocket_PostAnimCallback__FP4Moby(Moby *moby);
extern void FLARE_Reset__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(
    FLARE_Cluster *cluster, const FLARE_ClusterConfig *config, int count);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3,
                                         int a4);
extern int HUDHELP_IsHelpShowingWith__Fi(int id);
extern unsigned int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
    Moby *moby, const SOUND_ASSET_HANDLE *handle, float volume, float pitch, int loop,
    float distance, unsigned char c, int d);
extern void SOUND_SetVolume__FUif(unsigned int sound, float volume);

#define SHOW_HELP(text, id) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 1, 0); \
    } while (0)

static __inline__ const FLARE_ClusterConfig *GetFlareConfig(const EffectConfig *config)
{
    return &config->flare;
}

static __inline__ void ClearVector(VEC3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

int ShockRocket_Init__FP4Moby(Moby *self)
{
    ShockRocketState *state = self->state;
    unsigned int i;

    state->numTargets = 0;
    for (i = 0; i < 4; i++) {
        Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(&state->reticles[i], 0, 0x19,
                                                                   0x1A, g_reticleDefaultParams);
    }
    state->unk_10 = 0;
    state->unk_1C = 0;
    state->unk_C0 = 0;
    state->unk_14 = 0;
    state->unk_18 = 0;
    state->unk_C4 = 0;
    FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(g_pActivePlayer.player, &D_L03_002D83F8, &D_L03_002D8348,
                                               0.6f, 0.4f, 20.0f, 1);
    WEAPON_GetGroupMask__FRUsUii(&self->drawFlags, 5, -1);
    self->sub->postAnim = ShockRocket_PostAnimCallback__FP4Moby;
    state->unk_230 = 0;
    state->jets[0] = D_L03_003DAB48;
    state->jets[1] = D_L03_003DAB48;
    FLARE_Reset__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(&state->flares[0],
                                                           GetFlareConfig(&D_L03_003DAAA8), 2);
    FLARE_Reset__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(&state->flares[1],
                                                           GetFlareConfig(&D_L03_003DAAA8), 2);
    ClearVector(&state->unk_1B8);
    ClearVector(&state->unk_1C4);
    SHOW_HELP("ht_shock_rocket_intro", -0x60);
    if (!HUDHELP_IsHelpShowingWith__Fi(-0x60)) {
        if (GADGET_IsModInstalled__FUiUi(5, 0xB))
            SHOW_HELP("ht_shock_rocket_mod_lock", -0x61);
        if (!HUDHELP_IsHelpShowingWith__Fi(-0x61) && GADGET_IsModInstalled__FUiUi(5, 0xA))
            SHOW_HELP("ht_shock_rocket_mod_lockon", -0x62);
    }
    state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003DABC8, 1.0f,
                                                                         1.0f, 1, 1.0f, 0, 0);
    SOUND_SetVolume__FUif(state->sound, 0.0f);
    return 1;
}
