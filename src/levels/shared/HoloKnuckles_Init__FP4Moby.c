/* HoloKnuckles_Init__FP4Moby -- 444 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the holo knuckles: spawns the second one, clears the hologram list, adds
 * the hand manipulators and sets the first person view of the gadget.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

struct Moby;
typedef struct PLAYER PLAYER;

typedef struct ANIM_Manipulator {
    char pad_00[0x24];
} ANIM_Manipulator;

typedef struct ANIM_Mixer {
    char pad_00[0xB0];
    void (*postAnim)(struct Moby *moby);    /* 0xB0 */
} ANIM_Mixer;

typedef struct KnucklesState {
    int unk_00;
    struct Moby *akimbo;            /* 0x04 */
    int holo[16];                   /* 0x08 */
    int numHolo;                    /* 0x48 */
    int unk_4C;
    int unk_50;
    unsigned char unk_54;
    int unk_58;
    ANIM_Manipulator hand;          /* 0x5C */
    VEC3 handScale;                 /* 0x80 */
    int unk_8C;
    ANIM_Manipulator fist;          /* 0x90 */
    VEC3 fistScale;                 /* 0xB4 */
} KnucklesState;

typedef struct Moby {
    char pad_00[0x48];
    ANIM_Mixer *mixer;              /* 0x48 */
    char pad_4C[0xC];
    KnucklesState *state;           /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct GadgetData {
    char pad_00[0x5C];
    unsigned int level;             /* 0x5C */
} GadgetData;

extern struct {
    PLAYER *player;
} g_pActivePlayer;
extern const VEC3 D_L01_002AC3C0;
extern const VEC3 D_L01_002AC3D0;

extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern void MOBY_SetMeshGroupVisibility__FP4MobyUcb(Moby *moby, unsigned int group, int enabled);
extern Moby *HoloKnuckleAkimbo_Spawn__FP4MobyP6PLAYER(Moby *moby, PLAYER *player);
extern void HoloKnuckles_TurnOffAllHolo__FP4Moby(Moby *moby);
extern void ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(ANIM_Manipulator *m, unsigned int bone, unsigned int mode);
extern void ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(ANIM_Mixer *mixer, ANIM_Manipulator *m);
extern void FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(PLAYER *player, const VEC3 *a, const VEC3 *b, float f0, float f1, float f2, int flag);
extern void HoloKnuckles_PostAnimCallback__FP4Moby(Moby *moby);

static __inline__ void Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

int HoloKnuckles_Init__FP4Moby(Moby *self)
{
    KnucklesState *state = self->state;
    PLAYER *player = g_pActivePlayer.player;
    unsigned int i;

    state->unk_4C = 0;
    state->unk_58 = 0;
    state->unk_54 = 0;
    state->unk_50 = 0;
    self->flags |= 0x40020;
    if (GADGET_GetData__FUi(14)->level < 3) {
        MOBY_SetMeshGroupVisibility__FP4MobyUcb(self, 1, 0);
    }
    state->akimbo = HoloKnuckleAkimbo_Spawn__FP4MobyP6PLAYER(self, player);
    HoloKnuckles_TurnOffAllHolo__FP4Moby(self);
    if (state->akimbo != 0) {
        HoloKnuckles_TurnOffAllHolo__FP4Moby(state->akimbo);
    }
    for (i = 0; i < 16; i++) {
        state->holo[i] = 0;
    }
    state->numHolo = 0;
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(&state->hand, 3, 4);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(self->mixer, &state->hand);
    Set(&state->handScale, 1.0f, 1.0f, 1.0f);
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(&state->fist, 4, 4);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(self->mixer, &state->fist);
    Set(&state->fistScale, 1.5f, 1.5f, 1.5f);
    FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(g_pActivePlayer.player, &D_L01_002AC3D0, &D_L01_002AC3C0, 0.6f, 0.4f, 20.0f, 1);
    self->mixer->postAnim = HoloKnuckles_PostAnimCallback__FP4Moby;
    return 1;
}
