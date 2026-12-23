/* MoneyClipWeapon_Init__FP4Moby -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the money clip weapon: gun offsets, reticle and state, and lets its
 * help message be shown again the first time.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct PLAYER PLAYER;

typedef struct Reticle {
    char pad_00[0x34];
} Reticle;

typedef struct WeaponState {
    int unk_00;
    int unk_04;      /* 0x04 */
    Reticle reticle; /* 0x08 */
    int unk_3C;      /* 0x3C */
} WeaponState;

typedef struct Moby {
    char pad_00[0x58];
    WeaponState *state; /* 0x58 */
} Moby;

extern PLAYER *g_pActivePlayer;
extern const VEC3 D_L01_002AD448;
extern const VEC3 D_L01_002AD458;
extern char g_reticleDefaultParams[];
extern unsigned char g_moby_firstInit;

extern void FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(PLAYER *player, const VEC3 *a, const VEC3 *b,
                                                       float f0, float f1, float f2, int flag);
extern void Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(Reticle *r, int type, unsigned int a,
                                                                       unsigned int b, const void *params);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);

int MoneyClipWeapon_Init__FP4Moby(Moby *self)
{
    WeaponState *state = self->state;

    FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(g_pActivePlayer, &D_L01_002AD448, &D_L01_002AD458, 0.5f, 0.0f,
                                               10.0f, 0);
    Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(&state->reticle, 2, 0x19, 0x1A,
                                                               g_reticleDefaultParams);
    state->unk_3C = 0;
    state->unk_04 = 0;
    if (g_moby_firstInit) {
        HUDHELP_ForgetHelpWasShown__Fi(-0x175);
    }
    return 1;
}
