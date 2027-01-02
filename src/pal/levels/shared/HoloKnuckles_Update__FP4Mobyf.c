/* HoloKnuckles_Update__FP4Mobyf -- 512 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Per-frame update of the holo-knuckles: shows the defend hint, updates the
 * attached object and the hologram, and starts the hologram on a button press.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct SoundHandle {
    unsigned int word_00;
    unsigned int word_04;
} SoundHandle;

struct Moby;

typedef struct MobyType {
    char pad_00[0x1C];
    void (*update)(struct Moby *self, float dt);    /* 0x1C */
} MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x04];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x01];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    void *state;                    /* 0x58 */
    char pad_5C[0x08];
    int flags;                      /* 0x64 */
    char pad_68[0x08];
    float field_70;                 /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x94];
    unsigned int buttons;           /* 0x94 */
    char pad_98[0x1CC];
    unsigned int abilities;         /* 0x264 */
} PLAYER;

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short field_42;        /* 0x42 */
} GlobalVars;

typedef struct GadgetData {
    char pad_00[0x5C];
    unsigned int level;             /* 0x5C */
    int ammo;                       /* 0x60 */
} GadgetData;

typedef struct ANIM_Manipulator {
    char pad_00[0x34];
} ANIM_Manipulator;

typedef struct HoloKnucklesState {
    PLAYER *player;                 /* 0x00 */
    Moby *attached;                 /* 0x04 */
    char pad_08[0x40];
    int field_48;                   /* 0x48 */
    float cooldown;                 /* 0x4C */
    unsigned int holoState;         /* 0x50 */
    unsigned char holoStep;         /* 0x54 */
    float holoTime;                 /* 0x58 */
    ANIM_Manipulator manipA;        /* 0x5C */
    ANIM_Manipulator manipB;        /* 0x90 */
} HoloKnucklesState;

typedef struct AudioEventParams {
    float field_00;
    float field_04;
    float field_08;
    float field_0C;
    unsigned int field_10;
    unsigned char field_14;
} AudioEventParams;

#define SHOW_HINT(text, id) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 1, 0); \
    } while (0)

extern PLAYER *g_pActivePlayer;
extern GlobalVars *pGV;
extern const char D_L01_002A7D68[];             /* "ht_holoknuckle_defend" */
extern const char D_L01_002AC2D8[];             /* punch animation settings */
extern AudioEventParams D_L01_002AC3E0;
extern const SoundHandle D_L01_003ACEB0;

extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern int CLANK_IsDisguised__FP6PLAYER(PLAYER *player);
extern void HoloKnuckles_UpdateHolo__FP4MobyRUiRUcRfPC20ClankPunchAnimConfigP16ANIM_ManipulatorT5(Moby *self, unsigned int *state, unsigned char *step, float *time, const void *config, ANIM_Manipulator *a, ANIM_Manipulator *b);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern void AudioEvent_Create__FffffPC4VEC3Uib(float a, float b, float c, float d, const VEC3 *pos, unsigned int flags, int g);

void HoloKnuckles_Update__FP4Mobyf(Moby *self, float dt)
{
    HoloKnucklesState *state = (HoloKnucklesState *)self->state;
    GadgetData *gadget = GADGET_GetData__FUi(14);
    PLAYER *player = state->player;

    if (gadget->level >= 3) {
        SHOW_HINT(D_L01_002A7D68, -0xC2);
    }
    if (state->attached != 0) {
        state->attached->type->update(state->attached, dt);
    }
    if (CLANK_IsDisguised__FP6PLAYER(g_pActivePlayer)) {
        self->flags |= 0x20;
    } else {
        self->flags &= ~0x20;
    }
    HoloKnuckles_UpdateHolo__FP4MobyRUiRUcRfPC20ClankPunchAnimConfigP16ANIM_ManipulatorT5(self, &state->holoState, &state->holoStep, &state->holoTime, D_L01_002AC2D8, &state->manipA, &state->manipB);
    if (state->holoState == 0) {
        state->field_48 = 0;
    }
    if (state->cooldown > 0.0f) {
        state->cooldown -= 1.0f / 25.0f;
        if (state->cooldown < 0.0f) {
            state->cooldown = 0.0f;
        }
    } else if ((player->abilities & 0x22) == 0x22 && self->mode == 0) {
        if ((player->buttons & 0x40) || (pGV->field_42 != 0 && (player->buttons & 0x200))) {
            state->cooldown = 1.0f;
            if (gadget->ammo == 0) {
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L01_003ACEB0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            } else {
                self->field_70 = 0.0f;
                self->mode = 0x17;
                AudioEvent_Create__FffffPC4VEC3Uib(D_L01_002AC3E0.field_00, D_L01_002AC3E0.field_04, D_L01_002AC3E0.field_08, D_L01_002AC3E0.field_0C, &self->pos, D_L01_002AC3E0.field_10, D_L01_002AC3E0.field_14);
            }
        }
    }
}
