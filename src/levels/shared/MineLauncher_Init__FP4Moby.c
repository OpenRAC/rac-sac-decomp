/* MineLauncher_Init__FP4Moby -- 392 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the mine launcher: first person gun, reticle, materials and the help
 * texts for the weapon and its installed mods.
 */

typedef struct {
    int unk_00;
    int unk_04;             /* 0x04 */
    char reticle[0x34];     /* 0x08 */
    int unk_3C;             /* 0x3C */
} MineLauncherState;

typedef struct {
    char pad_00[0x58];
    MineLauncherState *state; /* 0x58 */
    char pad_5C[0x74 - 0x5C];
    unsigned short drawFlags; /* 0x74 */
} Moby;

extern void *g_pActivePlayer;
extern char D_L03_002D7780[];
extern char D_L03_002D7770[];
extern char g_reticleDefaultParams[];
extern int g_ParticleTextureHandles[];
extern unsigned int g_mlSphereDrawMaterial;
extern unsigned int g_mlSparkDrawMaterial;
extern const char D_L03_002D1E08[];
extern const char D_L03_002D1E18[];
extern const char D_L03_002D1E30[];

extern void FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(void *player, const void *a, const void *b, float f0, float f1, float f2, int flag);
extern void Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(void *r, int type, unsigned int a, unsigned int b, const void *params);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern void WEAPON_GetGroupMask__FRUsUii(unsigned short *mask, unsigned int group, int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern int HUDHELP_IsHelpShowingWith__Fi(int id);
extern unsigned int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);

#define SHOW_MOD_HELP(mod, text, id) \
    do { \
        if (GADGET_IsModInstalled__FUiUi(9, mod)) { \
            HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 1, 0); \
        } \
    } while (0)

int MineLauncher_Init__FP4Moby(Moby *self)
{
    MineLauncherState *state = self->state;

    FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(g_pActivePlayer, D_L03_002D7780, D_L03_002D7770, 0.6f, 0.4f, 20.0f, 1);
    Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(state->reticle, 1, 0x19, 0x1A, g_reticleDefaultParams);
    state->unk_04 = 0;
    state->unk_3C = 0;
    g_mlSphereDrawMaterial = DRAW_SetMaterialTexHandle__FUii(g_mlSphereDrawMaterial, g_ParticleTextureHandles[67]);
    g_mlSparkDrawMaterial = DRAW_SetMaterialTexHandle__FUii(g_mlSphereDrawMaterial, g_ParticleTextureHandles[199]);
    WEAPON_GetGroupMask__FRUsUii(&self->drawFlags, 9, -1);

    HUDHELP_showHelp__FPCciUibT3(D_L03_002D1E08, -82, 0xFFFFFFFF, 1, 0);
    if (!HUDHELP_IsHelpShowingWith__Fi(-82)) {
        SHOW_MOD_HELP(22, D_L03_002D1E18, -83);
        if (!HUDHELP_IsHelpShowingWith__Fi(-83)) {
            SHOW_MOD_HELP(23, D_L03_002D1E30, -84);
        }
    }
    return 1;
}
