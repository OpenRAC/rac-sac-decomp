/* WaitressTray_Refill__FP4Moby -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts refilling the tray: enters the refill phase with its sound and resets
 * the served flags, the timer and the drink rates.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x0 */
    unsigned int word_04;           /* 0x4 */
} SOUND_ASSET_HANDLE;

typedef struct WaitressTrayState {
    char pad_00[0x10];
    unsigned char field_10;         /* 0x10 */
    unsigned char field_11;         /* 0x11 */
    char pad_12[6];
    float field_18;                 /* 0x18 */
    float field_1C;                 /* 0x1C */
} WaitressTrayState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    WaitressTrayState *state;       /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

extern SOUND_ASSET_HANDLE D_L13_003A1C30;

extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby,
    const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int follow, float distance,
    unsigned char channel, int loop);

void WaitressTray_Refill__FP4Moby(Moby *moby)
{
    WaitressTrayState *state;

    moby->mode = 1;
    moby->phase = 2;
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L13_003A1C30, 1.0f, 1.0f, 1,
                                                          1.0f, 0, 0);
    state = moby->state;
    state->field_10 = 0;
    state->field_11 = 0;
    moby->timer = 3.0f;
    state->field_1C = state->field_18 = 0.003f;
}
