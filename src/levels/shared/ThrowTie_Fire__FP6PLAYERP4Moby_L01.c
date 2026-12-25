/* ThrowTie_Fire__FP6PLAYERP4Moby -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the throw: replaces the current sound of the tie by the throwing sound
 * of its upgrade level.
 */

typedef struct PLAYER PLAYER;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;                   /* 0x00 */
    unsigned int word_04;                   /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct GadgetData {
    char pad_00[0x5C];
    unsigned int level;                     /* 0x5C */
} GadgetData;

typedef struct TieState {
    char pad_00[0x1CC];
    unsigned int sound;                     /* 0x1CC */
} TieState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0x12];
    TieState *state;                        /* 0x58 */
} Moby;

extern SOUND_ASSET_HANDLE D_L01_003B0E00[];
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume,
                                                              float pitch, int attached, float distance,
                                                              unsigned char priority, int loop);

int ThrowTie_Fire__FP6PLAYERP4Moby(PLAYER *player, Moby *moby)
{
    TieState *state = moby->state;
    GadgetData *data;
    int index;

    moby->mode = 1;
    MOBY_StopSound__FUi(state->sound);
    data = GADGET_GetData__FUi(11);
    index = 1;
    if (data->level >= 3)
        index = 4;
    state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
        moby, &D_L01_003B0E00[index], 1.0f, 1.0f, 1, 1.0f, 0, 0);
    return 1;
}
