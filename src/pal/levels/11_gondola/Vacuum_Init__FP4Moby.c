/* Vacuum_Init__FP4Moby -- 308 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sets up the vacuum gadget: finds the player's suction manager, clears the
 * state, installs the animation callback and the reticle, and gives the
 * player the gun's first-person offsets. The first state word is cleared
 * twice, before and after the manager is looked up.
 */

typedef struct PLAYER PLAYER;

typedef struct Reticle {
    char data[0x328];
} Reticle;

typedef struct SoundHandle {
    int id;                         /* 0x00 */
} SoundHandle;

typedef struct VacuumState {
    int unk_00;                     /* 0x000 */
    void *manager;                  /* 0x004 */
    int unk_08;                     /* 0x008 */
    int unk_0C;                     /* 0x00C */
    int unk_10;                     /* 0x010 */
    int unk_14;                     /* 0x014 */
    int unk_18;                     /* 0x018 */
    int unk_1C;                     /* 0x01C */
    int unk_20;                     /* 0x020 */
    int upgraded;                   /* 0x024 */
    Reticle reticle;                /* 0x028 */
    SoundHandle sound;              /* 0x350 */
    unsigned char unk_354;          /* 0x354 */
    unsigned char unk_355;          /* 0x355 */
} VacuumState;

struct Moby;

typedef struct AnimState {
    char pad_00[0xB0];
    void (*callback)(struct Moby *moby); /* 0xB0 */
} AnimState;

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;            /* 0x46 */
    AnimState *anim;                /* 0x48 */
    char pad_4C[0xC];
    VacuumState *state;             /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct GadgetData {
    char pad_00[0x60];
    int upgrade;                    /* 0x60 */
} GadgetData;

typedef struct ActivePlayer {
    PLAYER *player;                 /* 0x00 */
} ActivePlayer;

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

extern ActivePlayer g_pActivePlayer;
extern char g_reticleDefaultParams[];
extern VEC3 D_L11_002C7860;
extern VEC3 g_vacuumShotOffset;
extern SoundHandle G_invalidSoundHandle;

extern void *SuckCannonManager_Find__FP6PLAYER(PLAYER *player);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern void Vacuum_AnimCB__FP4Moby(Moby *moby);
extern void Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(
    Reticle *reticle, int type, unsigned int a, unsigned int b, const void *params);
extern void FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(PLAYER *player, const VEC3 *gunOffset,
                                                       const VEC3 *shotOffset, float a, float b,
                                                       float c, int flag);

int Vacuum_Init__FP4Moby(Moby *self)
{
    VacuumState *state = self->state;

    state->unk_00 = 0;
    state->unk_20 = 0;
    state->manager = SuckCannonManager_Find__FP6PLAYER(g_pActivePlayer.player);
    if (state->manager == 0)
        return 0;
    state->unk_00 = 0;
    if (GADGET_GetData__FUi(20)->upgrade != 0)
        state->upgraded = 1;
    else
        state->upgraded = 0;
    self->phase = 0;
    state->unk_18 = -1;
    state->unk_1C = 500;
    state->unk_0C = 0;
    state->unk_10 = 0;
    state->unk_14 = 0;
    state->unk_354 = 0;
    state->unk_08 = 0;
    state->unk_355 = 0;
    self->anim->callback = Vacuum_AnimCB__FP4Moby;
    self->flags |= 0x40000;
    Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(&state->reticle, 0, 25, 26,
                                                               g_reticleDefaultParams);
    FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(g_pActivePlayer.player, &D_L11_002C7860,
                                               &g_vacuumShotOffset, 0.6f, 0.4f, 30.0f, 1);
    state->sound = G_invalidSoundHandle;
    return 1;
}
