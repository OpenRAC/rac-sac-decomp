/* GiantQwarkBlaster_Init__FP4Moby -- 276 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Prepares the blaster state, its reticle and cubic lasers, and puts the gun in
 * the hand of the active player.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 forward;               /* 0x10 */
    VEC4 up;                    /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    char pad_40[0x5];
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47[0xD];
    void *params;               /* 0x54 */
    void *state;                /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x371];
    unsigned char gadgetInHand; /* 0x371 */
} PLAYER;

typedef struct GlobalVars {
    char pad_00[0x42];
    short unk_42;               /* 0x42 */
} GlobalVars;

typedef struct GiantQwarkBlaster {
    int unk_00;                 /* 0x00 */
    float unk_04;               /* 0x04 */
    char reticle[0x28];         /* 0x08 */
    Moby *target;               /* 0x30 */
    char lasers[0x50];          /* 0x34 */
    unsigned char unk_84;       /* 0x84 */
    unsigned char stopRequested; /* 0x85 */
    unsigned char unk_86;       /* 0x86 */
} GiantQwarkBlaster;

extern PLAYER *g_pActivePlayer;
extern GlobalVars *pGV;
extern int G_levelId;
extern char g_reticleDefaultParams[];
extern const VEC3 D_L05_00238630;       /* muzzle offset */
extern const VEC3 D_L05_00238650;
extern char D_L05_00336BA0[];           /* cubic laser configuration */
extern unsigned char D_L05_00203410;

extern void MOBY_SetMeshGroupVisibility__FP4MobyUcb(Moby *moby, unsigned int group, int enabled);
extern void Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(
    void *reticle, int type, unsigned int a, unsigned int b, const void *params);
extern void FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(
    PLAYER *player, const VEC3 *a, const VEC3 *b, float f0, float f1, float f2, int flag);
extern void CubicLaser_TroupeCreate__FP16CubicLaserTroupePC16CubicLaserConfig(
    void *troupe, const void *config);

int GiantQwarkBlaster_Init__FP4Moby(Moby *moby)
{
    GiantQwarkBlaster *self = moby->state;

    self->unk_00 = 0;
    MOBY_SetMeshGroupVisibility__FP4MobyUcb(moby, 1, 0);
    Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(
        self->reticle, 0, 25, 26, g_reticleDefaultParams);
    self->target = 0;
    self->unk_04 = 7.0f;
    moby->phase = 0;
    FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(
        g_pActivePlayer, &D_L05_00238650, &D_L05_00238630, 0.6f, 0.4f, 20.0f, 1);
    self->unk_86 = 0;
    CubicLaser_TroupeCreate__FP16CubicLaserTroupePC16CubicLaserConfig(self->lasers, D_L05_00336BA0);
    if (G_levelId == 5) {
        self->unk_84 = 1;
    }
    g_pActivePlayer->gadgetInHand = 1;
    if (D_L05_00203410) {
        pGV->unk_42 = 1;
    }
    D_L05_00203410 = 0;
    return 1;
}
