/* Lvl07CameraBottom_Goop__FP4Moby -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blinds the camera with goop: hides it and its light, destroys the flashlight and
 * plays the sound.
 */

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct SOUND_ASSET_HANDLE {
    u32 word_00;
    u32 word_04;
} SOUND_ASSET_HANDLE;

typedef struct Moby {
    char pad_00[0x58];
    struct State *state;                    /* 0x58 */
    char pad_5C[0x18];
    u16 drawFlags;                          /* 0x74 */
} Moby;

typedef struct State {
    char pad_00[8];
    Moby *light;                            /* 0x08 */
    struct Flashlight *flashlight;          /* 0x0C */
    char pad_10[0x10];
    u8 unk_20;                              /* 0x20 */
    char pad_21;
    u8 gooped;                              /* 0x22 */
} State;

extern SOUND_ASSET_HANDLE g_Lvl07Camera_soundHandle;

extern void Flashlight_Destroy__FP10Flashlight(struct Flashlight *flashlight);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
    Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int a, float distance, u8 b, int c);

void Lvl07CameraBottom_Goop__FP4Moby(Moby *self)
{
    State *state = self->state;

    state->gooped = 1;
    state->unk_20 = 0;
    self->drawFlags = 0;
    state->light->drawFlags = 0;
    if (state->flashlight != 0) {
        Flashlight_Destroy__FP10Flashlight(state->flashlight);
        state->flashlight = 0;
    }
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
        self, &g_Lvl07Camera_soundHandle, 1.0f, 1.0f, 1, 1.0f, 0, 0);
}
