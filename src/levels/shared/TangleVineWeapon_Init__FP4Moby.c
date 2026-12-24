/* TangleVineWeapon_Init__FP4Moby -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the first-person gun view, the aiming reticle and the first
 * blossom held in the hand.
 */

struct Moby;

typedef struct Sub {
    char pad_00[0xB4];
    void (*modifyJoints)(struct Moby *moby);    /* 0xB4 */
} Sub;

typedef struct WeaponState {
    void *player;                   /* 0x00 */
    struct Moby *blossom;           /* 0x04 */
    char reticle[0x28];             /* 0x08 */
    float target[3];                /* 0x30 */
    unsigned char targetValid;      /* 0x3C */
    unsigned char needsCallback;    /* 0x3D */
} WeaponState;

typedef struct Moby {
    char pad_00[0x48];
    Sub *sub;                       /* 0x48 */
    char pad_4C[0xC];
    WeaponState *state;             /* 0x58 */
} Moby;

extern void *g_pActivePlayer;
extern char D_L01_002ADE68[];
extern char D_L01_002ADE78[];
extern char g_reticleDefaultParams[];
extern void FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(void *player, const void *a, const void *b,
                                                       float f0, float f1, float f2, int flag);
extern int Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(void *r, int type,
                                                                      unsigned a, unsigned b,
                                                                      const void *params);
extern Moby *TangleVineBlossom_Spawn__Fv(void);
extern void TangleVineWeapon_ModifyJointsCallback__FP4Moby(Moby *moby);

static __inline__ void SpawnBlossom(WeaponState *state)
{
    state->blossom = TangleVineBlossom_Spawn__Fv();
    if (state->blossom != 0) {
        state->blossom->sub->modifyJoints = TangleVineWeapon_ModifyJointsCallback__FP4Moby;
    }
}

int TangleVineWeapon_Init__FP4Moby(Moby *self)
{
    WeaponState *state = self->state;

    FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(g_pActivePlayer, D_L01_002ADE68, D_L01_002ADE78,
                                               0.5f, 0.0f, 10.0f, 0);
    Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(state->reticle, 2, 25, 26,
                                                               g_reticleDefaultParams);
    SpawnBlossom(state);
    state->needsCallback = 1;
    return 1;
}
