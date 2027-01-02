/* Walloper_Update__FP4Mobyf -- 424 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the walloper gauntlet: hides the weapon hand, counts the swing delay
 * down, and starts a charged or a plain punch when the fire button is pressed.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;               /* 0x00 */
    unsigned int word_04;               /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct RATCHET {
    char pad_000[0x94];
    int buttons;                        /* 0x094 */
    char pad_098[0x1C8];
    unsigned long long flags;           /* 0x260 */
} RATCHET;

typedef struct WalloperState {
    RATCHET *owner;                     /* 0x00 */
    char pad_04[0x20];
    float delay;                        /* 0x24 */
    char pad_28[0xC];
    VEC3 emitPos;                       /* 0x34 */
} WalloperState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;                 /* 0x45 */
    char pad_46[0x12];
    WalloperState *state;               /* 0x58 */
    char pad_5C[0x14];
    float timer;                        /* 0x70 */
} Moby;

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short field_42;            /* 0x42 */
} GlobalVars;

typedef struct GlobalVarsRef {
    GlobalVars *instance;               /* 0x00 */
} GlobalVarsRef;

typedef struct GadgetData {
    char pad_00[0x60];
    int charged;                        /* 0x60 */
} GadgetData;

extern GlobalVarsRef pGV;
extern const SOUND_ASSET_HANDLE D_L03_003DACF8;
extern const SOUND_ASSET_HANDLE D_L03_003DACF0;
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern unsigned int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern void RATCHET_SetWeaponHandVisibility__FP7RATCHETb(RATCHET *self, int visible);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int follow, float distance, unsigned char channel, int loop);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);

void Walloper_Update__FP4Mobyf(Moby *self, float dt)
{
    WalloperState *state = self->state;
    GadgetData *data = GADGET_GetData__FUi(6);
    RATCHET *owner = state->owner;

    RATCHET_SetWeaponHandVisibility__FP7RATCHETb(owner, 0);
    if (state->delay > 0.0f) {
        state->delay -= 1.0f / 25.0f;
        if (state->delay < 0.0f)
            state->delay = 0.0f;
    } else if ((owner->flags & 0x2200000000ULL) == 0x2200000000ULL && self->mode == 0) {
        if ((owner->buttons & 0x40) || (pGV.instance->field_42 != 0 && (owner->buttons & 0x200))) {
            if (data->charged != 0) {
                state->delay = 1.0f;
                self->mode = 20;
                self->timer = 0.0f;
                if (GADGET_IsModInstalled__FUiUi(6, 13))
                    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003DACF8, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            } else {
                state->delay = 1.0f;
                self->mode = 1;
                self->timer = 30.0f;
                FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(43, &state->emitPos);
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003DACF0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            }
        }
    }
}
