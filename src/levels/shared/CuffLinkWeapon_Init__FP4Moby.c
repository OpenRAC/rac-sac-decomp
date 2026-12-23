/* CuffLinkWeapon_Init__FP4Moby -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the cuff-link weapon: places it in the first-person view, initialises its
 * two reticles and lets its help message show again. Always returns 1.
 */

typedef struct State {
    char pad_00[8];
    char reticle[2][0x28];      /* 0x08 */
    char pad_58[0xC];
    int unk_64;
} State;

typedef struct Moby {
    char pad_00[0x58];
    State *state;               /* 0x58 */
} Moby;

extern void *g_pActivePlayer;
extern char D_L01_002ABB20[];
extern char D_L01_002ABB30[];
extern char g_reticleDefaultParams[];
extern unsigned char g_moby_firstInit;
extern void FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(void *player, const void *a, const void *b, float f0, float f1, float f2, int flag);
extern void Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(void *r, int type, unsigned int a, unsigned int b, const void *params);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);

int CuffLinkWeapon_Init__FP4Moby(Moby *self)
{
    State *state = self->state;

    FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(g_pActivePlayer, D_L01_002ABB20, D_L01_002ABB30, 0.5f, 0.0f, 10.0f, 0);
    Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(state->reticle[0], 2, 0x19, 0x1A, g_reticleDefaultParams);
    Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(state->reticle[1], 0, 0x19, 0x1A, g_reticleDefaultParams);
    state->unk_64 = 0;
    if (g_moby_firstInit)
        HUDHELP_ForgetHelpWasShown__Fi(-0x17E);
    return 1;
}
