/* PorkBombGun_Init__FP4Moby -- 348 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the pork bomb gun: its reticle, its draw group, the help texts of
 * the gun and of its installed mods, and the first person gun offsets.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct PLAYER PLAYER;
typedef struct Moby Moby;

typedef struct Reticle {
    char pad_00[0x28];
} Reticle;

typedef struct PorkBombGunState {
    PLAYER *player;                 /* 0x00 */
    Moby *bomb;                     /* 0x04 */
    int unk_08;                     /* 0x08 */
    Reticle reticle;                /* 0x0C */
    float cooldown;                 /* 0x34 */
    float reloadTime;               /* 0x38 */
    unsigned char reloaded;         /* 0x3C */
} PorkBombGunState;

typedef struct MobySub {
    char pad_00[0xB0];
    void (*postAnim)(Moby *moby);   /* 0xB0 */
} MobySub;

struct Moby {
    char pad_00[0x48];
    MobySub *sub;                   /* 0x48 */
    char pad_4C[0xC];
    PorkBombGunState *state;        /* 0x58 */
    char pad_5C[0x18];
    unsigned short drawFlags;       /* 0x74 */
};

extern char g_reticleDefaultParams[];
extern PLAYER *g_pActivePlayer;
extern const char D_L03_002D21F8[];
extern const char D_L03_002D2208[];
extern const char D_L03_002D2220[];
extern const VEC3 D_L03_002D7C38;
extern const VEC3 D_L03_002D7C28;

extern void PorkBombGun_PostAnimCB__FP4Moby(Moby *moby);
extern void Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(void *r, int type, unsigned a, unsigned b, const void *params);
extern void WEAPON_GetGroupMask__FRUsUii(unsigned short *mask, unsigned int group, int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern int HUDHELP_IsHelpShowingWith__Fi(int id);
extern unsigned int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern void FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(PLAYER *player, const VEC3 *a, const VEC3 *b, float f0, float f1, float f2, int flag);

#define SHOW_HELP(text, id) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 1, 0); \
    } while (0)

int PorkBombGun_Init__FP4Moby(Moby *moby)
{
    PorkBombGunState *state = moby->state;

    state->cooldown = 0.0f;
    state->reloadTime = 0.0f;
    state->reloaded = 0;
    state->bomb = 0;
    state->unk_08 = 0;
    Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(&state->reticle, 1, 0x19, 0x1A, g_reticleDefaultParams);
    moby->sub->postAnim = PorkBombGun_PostAnimCB__FP4Moby;
    WEAPON_GetGroupMask__FRUsUii(&moby->drawFlags, 8, -1);

    SHOW_HELP(D_L03_002D21F8, -0x59);
    if (!HUDHELP_IsHelpShowingWith__Fi(-0x59)) {
        if (GADGET_IsModInstalled__FUiUi(8, 0x14)) {
            SHOW_HELP(D_L03_002D2208, -0x5A);
        }
        if (!HUDHELP_IsHelpShowingWith__Fi(-0x5A)) {
            if (GADGET_IsModInstalled__FUiUi(8, 0x13)) {
                SHOW_HELP(D_L03_002D2220, -0x5B);
            }
        }
    }

    FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(g_pActivePlayer, &D_L03_002D7C38, &D_L03_002D7C28, 0.6f, 0.4f, 20.0f, 1);
    return 1;
}
