/* QwarkBlaster_Init__FP4Moby -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares Qwark's blaster: hides one of its mesh groups, sets up the reticle and
 * the first person view of the gun, and clears the target.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct PLAYER {
    char pad_000[0x20];
    VEC3 forward;                           /* 0x020 */
    char pad_02C[0x238];
    unsigned int unk_264_0 : 20;            /* 0x264 */
    unsigned int unk_264_20 : 1;
    unsigned int unk_264_21 : 11;
} PLAYER;

typedef struct Reticle { char pad_00[0x28]; } Reticle;

typedef struct BlasterState {
    PLAYER *owner;                          /* 0x00 */
    int cooldown;                           /* 0x04 */
    Reticle reticle;                        /* 0x08 */
    struct Moby *target;                    /* 0x30 */
    unsigned char unk_34;                   /* 0x34 */
} BlasterState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[9];
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    unsigned char unk_47;                   /* 0x47 */
    char pad_48[0x10];
    BlasterState *state;                    /* 0x58 */
} Moby;

typedef struct ActivePlayer { PLAYER *player; } ActivePlayer;

extern ActivePlayer g_pActivePlayer;
extern char g_reticleDefaultParams[];
extern const VEC3 D_L11_002C6B98;
extern const VEC3 D_L11_002C6BA8;

extern void MOBY_SetMeshGroupVisibility__FP4MobyUcb(Moby *moby, unsigned int group, int visible);
extern int Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(Reticle *reticle, int type, unsigned int a, unsigned int b, const void *params);
extern void FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(PLAYER *player, const VEC3 *a, const VEC3 *b, float c, float d, float e, int f);

int QwarkBlaster_Init__FP4Moby(Moby *self)
{
    BlasterState *state = self->state;

    state->owner = 0;
    MOBY_SetMeshGroupVisibility__FP4MobyUcb(self, 1, 0);
    Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(&state->reticle, 0, 0x19, 0x1A, g_reticleDefaultParams);
    state->target = 0;
    state->cooldown = 19;
    self->phase = 0;
    FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(g_pActivePlayer.player, &D_L11_002C6BA8, &D_L11_002C6B98, 0.6f, 0.4f, 20.0f, 1);
    state->unk_34 = 0;
    self->unk_47 = 1;
    return 1;
}
