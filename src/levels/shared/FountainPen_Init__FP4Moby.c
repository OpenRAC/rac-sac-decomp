/* FountainPen_Init__FP4Moby -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the fountain pen in the hands of the player: sets the first person gun
 * offsets and the reticle, plays the draw sound and shows the first help text.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

struct PLAYER;
typedef struct Moby Moby;

typedef struct MobyAnim {
    char pad_00[0xB0];
    void (*postAnim)(Moby *moby);   /* 0xB0 */
} MobyAnim;

typedef struct PenState {
    struct PLAYER *player;      /* 0x00 */
    char reticle[0x28];         /* 0x04 */
    unsigned char fired;        /* 0x2C */
} PenState;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    char pad_46[2];
    MobyAnim *anim;             /* 0x48 */
    char pad_4C[0xC];
    PenState *state;            /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
    char pad_68[8];
    float timer;                /* 0x70 */
    unsigned short drawFlags;   /* 0x74 */
};

extern struct PLAYER *g_pActivePlayer;
extern const VEC3 D_L01_002ABF98;
extern const VEC3 g_zeroVec3;
extern const char g_reticleDefaultParams[];
extern SOUND_ASSET_HANDLE G_fountainPenSoundHandle[3];

extern void FountainPen_PostAnimCallback__FP4Moby(Moby *moby);
extern void WEAPON_GetGroupMask__FRUsUii(unsigned short *mask, unsigned int group, int id);
extern void FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(struct PLAYER *player, const VEC3 *offset, const VEC3 *rotation, float f0, float f1, float f2, int flag);
extern void Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(void *reticle, int type, unsigned int a, unsigned int b, const void *params);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SOUND_ASSET_HANDLE *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);

#define SHOW_HELP(text) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, -0x81, 0xFFFFFFFF, 1, 0); \
    } while (0)

int FountainPen_Init__FP4Moby(Moby *self)
{
    PenState *state = self->state;

    self->anim->postAnim = FountainPen_PostAnimCallback__FP4Moby;
    WEAPON_GetGroupMask__FRUsUii(&self->drawFlags, 15, -1);
    FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(g_pActivePlayer, &D_L01_002ABF98, &g_zeroVec3, 0.6f, 0.4f, 3.0f, 1);
    self->flags |= 0x40000;
    self->timer = 0.0f;
    state->fired = 0;
    Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(state->reticle, 6, 0x19, 0x1A, g_reticleDefaultParams);
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, G_fountainPenSoundHandle, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    SHOW_HELP("ht_blackout_pen_intro");
    return 1;
}
