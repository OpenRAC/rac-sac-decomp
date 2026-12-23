/* Arena1CellBridge_Retract__FP4Moby -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts retracting an extended cell bridge and plays its sound.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct CellBridgeState {
    char pad_00[0x28];
    int sound;                      /* 0x28 */
} CellBridgeState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    void *state;                    /* 0x58 */
} Moby;

extern const SOUND_ASSET_HANDLE D_L03_003D5AF0;

extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *asset,
    const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);

void Arena1CellBridge_Retract__FP4Moby(Moby *self)
{
    CellBridgeState *state = self->state;

    if (self->mode == 2) {
        state->sound = SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L03_003D5AF0, &self->pos,
                                                                                       1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        self->mode = 3;
    }
}
