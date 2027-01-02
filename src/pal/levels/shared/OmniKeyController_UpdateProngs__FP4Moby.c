/* OmniKeyController_UpdateProngs__FP4Moby -- 864 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Advances every prong of the omni-key minigame, drops the held tile on the
 * last merged prong when requested, and eases the cursor to its prong.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct SoundHandle {
    unsigned int id;
} SoundHandle;

typedef struct OmniKeyTile {
    int type; /* 0x00 */
    char pad_04[4];
    float height; /* 0x08 */
    char pad_0C[0x15 - 0xC];
    unsigned char unk_15; /* 0x15 */
    char pad_16[2];
} OmniKeyTile;

typedef struct OmniKeyProng {
    OmniKeyTile tile;      /* 0x00 */
    OmniKeyTile extraTile; /* 0x18 */
    int state;             /* 0x30 */
    int timer;             /* 0x34 */
    char pad_38[0x44 - 0x38];
    int height;                 /* 0x44 */
    unsigned char hasExtraTile; /* 0x48 */
    char pad_49[3];
} OmniKeyProng;

typedef struct ControllerState {
    int cursor;            /* 0x000 */
    unsigned char unk_004; /* 0x004 */
    unsigned char unk_005; /* 0x005 */
    char pad_006[2];
    OmniKeyProng prongs[9]; /* 0x008 */
    int unk_2B4;            /* 0x2B4 */
    char pad_2B8[0xABC - 0x2B8];
    unsigned char unk_ABC; /* 0xABC */
    unsigned char unk_ABD; /* 0xABD */
    char pad_ABE[0xAC4 - 0xABE];
    float unk_AC4; /* 0xAC4 */
    char pad_AC8[0xAEC - 0xAC8];
    float cursorPos; /* 0xAEC */
    int unk_AF0;     /* 0xAF0 */
    char pad_AF4[4];
    float cursorOffset; /* 0xAF8 */
    int lastType;       /* 0xAFC */
} ControllerState;

typedef struct ControllerParams {
    char pad_00[4];
    int prongCount; /* 0x04 */
} ControllerParams;

typedef struct Moby {
    char pad_00[0x54];
    ControllerParams *params; /* 0x54 */
    ControllerState *state;   /* 0x58 */
} Moby;

extern SoundHandle D_L04_003D14E0;

extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SoundHandle *h, const VEC3 *pos,
    float volume, float pitch, int a, float b, float c, float d);
extern void OmniKeyController_UpdateProngs_Animate__FP4MobyP12OmniKeyProngP11OmniKeyTile(Moby *self,
    OmniKeyProng *prong, OmniKeyTile *tile);
extern void OmniKeyController_UpdateProngs_MergePair__FP4MobyP12OmniKeyProngP11OmniKeyTile(Moby *self,
    OmniKeyProng *prong, OmniKeyTile *tile);
extern void OmniKeyController_UpdateProngs_Merge__FP4MobyP12OmniKeyProngP11OmniKeyTile(Moby *self,
    OmniKeyProng *prong, OmniKeyTile *tile);
extern int OmniKeyController_UpdateProngs_DropTile__FP4MobyP12OmniKeyProngP11OmniKeyTile(Moby *self,
    OmniKeyProng *prong, OmniKeyTile *tile);
extern int OmniKeyProng_GetProngEndPoint__Fv(void);

static __inline__ int NearlyEqual(float a, float b, float epsilon)
{
    return __builtin_fabsf(a - b) < epsilon;
}

void OmniKeyController_UpdateProngs__FP4Moby(Moby *self)
{
    ControllerState *state = self->state;
    ControllerParams *params = self->params;
    int best;
    int i;

    state->unk_AC4 = 9999.0f;
    state->unk_ABC = 0;
    state->unk_ABD = 0;
    if (state->unk_AF0 < 10) {
        state->unk_AF0++;
    }

    best = -1;
    for (i = 0; i < params->prongCount; i++) {
        OmniKeyProng *prong = &state->prongs[i];

        if (prong->state >= 1 && prong->state <= 3 && prong->hasExtraTile && state->unk_005) {
            int type;

            SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
                &D_L04_003D14E0, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            type = prong->tile.type;
            prong->tile.type = prong->extraTile.type;
            prong->extraTile.type = type;
        }

        if (prong->state == 1) {
            OmniKeyController_UpdateProngs_Animate__FP4MobyP12OmniKeyProngP11OmniKeyTile(self, prong, &prong->tile);
        } else if (prong->state == 3) {
            OmniKeyController_UpdateProngs_MergePair__FP4MobyP12OmniKeyProngP11OmniKeyTile(self, prong, &prong->tile);
        } else if (prong->state == 2) {
            OmniKeyController_UpdateProngs_Merge__FP4MobyP12OmniKeyProngP11OmniKeyTile(self, prong, &prong->tile);
            if (prong->tile.height >= OmniKeyProng_GetProngEndPoint__Fv()) {
                if (OmniKeyController_UpdateProngs_DropTile__FP4MobyP12OmniKeyProngP11OmniKeyTile(
                        self, prong, &prong->tile)) {
                    continue;
                }
                return;
            }
            if (best == -1 || state->prongs[best].timer < prong->timer) {
                best = i;
            }
            prong->timer++;
        } else if (prong->state == 4) {
            if (--prong->timer < 0) {
                prong->state = 0;
            }
        }
    }

    if (state->unk_004 && state->unk_AF0 >= 10 && best >= 0) {
        OmniKeyProng *prong = &state->prongs[best];
        int end = OmniKeyProng_GetProngEndPoint__Fv();

        prong->timer = 0;
        prong->tile.unk_15 = 1;
        state->lastType = prong->tile.type;
        if (prong->hasExtraTile) {
            prong->extraTile.unk_15 = 1;
            prong->extraTile.height = end;
            prong->tile.height = end + 19;
        } else {
            prong->tile.height = end;
        }
        if (state->unk_2B4 >= 13) {
            state->unk_2B4 = 12;
        }
    }

    {
        float target = state->cursor;
        unsigned char near;

        state->cursorOffset = 0.0f;
        near = NearlyEqual(state->cursorPos, target, 0.00001f);
        if (!near) {
            state->cursorPos += (target - state->cursorPos) * (10.0f * (1.0f / 25.0f));
            near = NearlyEqual(state->cursorPos, target, 0.01f);
            if (near) {
                state->cursorPos = target;
            } else {
                state->cursorOffset = state->cursorPos - target;
            }
        }
    }
}
