/* Blaster_Init__FP4Moby -- 484 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sets up a new blaster: clears its state, prepares both reticles, the glow and
 * the light, spawns the second blaster, shows the help message for the weapon or
 * for a newly installed mod and selects the first person gun.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    int unk_00;                 /* 0x00 */
    float unk_04;               /* 0x04 */
    int unk_08;                 /* 0x08 */
    struct Moby *second;        /* 0x0C */
    int targets[2];             /* 0x10 */
    char reticle[0x28];         /* 0x18 */
    char reticle2[0x28];        /* 0x40 */
    char light[0x24];           /* 0x68 */
    char glow[0x28];            /* 0x8C */
    int unk_B4;                 /* 0xB4 */
    unsigned char unk_B8;       /* 0xB8 */
    unsigned char unk_B9;       /* 0xB9 */
    unsigned char locked[2];    /* 0xBA */
    int unk_BC;
    int unk_C0;                 /* 0xC0 */
} BlasterState;

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;        /* 0x46 */
    char pad_47[0x11];
    BlasterState *state;        /* 0x58 */
    char pad_5C[0x18];
    unsigned short drawFlags;   /* 0x74 */
} Moby;

extern char g_reticleDefaultParams[];
extern void *g_pActivePlayer;
extern const char D_L03_002D0CD0[];     /* "ht_lacerators_intro" */
extern const char D_L03_002D0CE8[];     /* "ht_lacerators_mod_seeking" */
extern const char D_L03_002D0D08[];     /* "ht_lacerators_mod_lockon" */
extern VEC3 D_L03_002D6600;
extern VEC4 D_L03_002D65F0;

extern void Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(void *r, int type, unsigned int a, unsigned int b, const void *params);
extern void BlasterShared_InitBlasterGlow__FP15BlasterGlowVars(void *glow);
extern void BlasterShared_InitLight__FP16BlasterLightVars(void *light);
extern void WEAPON_GetGroupMask__FRUsUii(unsigned short *mask, unsigned int group, int id);
extern Moby *BlasterAkimbo_Spawn__FP4MobyP6PLAYER(Moby *self, void *player);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern int HUDHELP_IsHelpShowingWith__Fi(int id);
extern unsigned int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern void FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(void *player, const void *a, const void *b, float f0, float f1, float f2, int flag);

#define SHOW_HELP(text, id)                                                 \
    do {                                                                    \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 1, 0);           \
    } while (0)

int Blaster_Init__FP4Moby(Moby *self)
{
    BlasterState *state = self->state;
    unsigned int i;

    state->unk_00 = 0;
    Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(state->reticle, 0, 0x19, 0x1A, g_reticleDefaultParams);
    Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(state->reticle2, 0, 0x19, 0x1A, g_reticleDefaultParams);
    BlasterShared_InitBlasterGlow__FP15BlasterGlowVars(state->glow);
    BlasterShared_InitLight__FP16BlasterLightVars(state->light);
    state->unk_04 = 10.0f * (1.0f / 25.0f);
    state->unk_08 = 0;
    state->unk_B8 = 0;
    state->unk_C0 = 0;
    state->unk_B9 = 0;
    self->phase = 0;
    WEAPON_GetGroupMask__FRUsUii(&self->drawFlags, 2, -1);
    state->second = BlasterAkimbo_Spawn__FP4MobyP6PLAYER(self, g_pActivePlayer);
    for (i = 0; i < 2; i++) {
        state->targets[i] = 0;
        state->locked[i] = 0;
    }
    state->unk_B4 = 0;
    SHOW_HELP(D_L03_002D0CD0, -0x4F);
    if (!HUDHELP_IsHelpShowingWith__Fi(-0x4F)) {
        if (GADGET_IsModInstalled__FUiUi(2, 1)) {
            SHOW_HELP(D_L03_002D0CE8, -0x50);
        }
        if (!HUDHELP_IsHelpShowingWith__Fi(-0x50)) {
            if (GADGET_IsModInstalled__FUiUi(2, 2)) {
                SHOW_HELP(D_L03_002D0D08, -0x51);
            }
        }
    }
    FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(g_pActivePlayer, &D_L03_002D6600, &D_L03_002D65F0, 0.6f, 0.4f, 20.0f, 1);
    return 1;
}
