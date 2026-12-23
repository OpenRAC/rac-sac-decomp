/* ElectricTile_Update__FP4Mobyf -- 380 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs an electric floor tile: silences it when it goes off, keeps the shared
 * hum and the sparks alive while it is on, and counts down its delay.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct TileState {
    char pad_00[0x30];
    int delay;                      /* 0x30 */
    char pad_34[4];
    unsigned int sound;             /* 0x38 */
} TileState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    TileState *state;               /* 0x58 */
} Moby;

/* What the electric tiles share. */
typedef struct TileHum {
    int playing;                    /* 0x00, tiles that are playing their hum */
} TileHum;

enum { TILE_IDLE = 1, TILE_ON = 2, TILE_DELAYED = 3 };

extern unsigned int G_invalidSoundHandle;
extern TileHum D_L07_0025B1B4;

extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);
extern unsigned int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id,
    const VEC3 *pos, float f0, float f1, int flag, float f2, float f3, float f4);
extern void ElectricTile_ShowSparks__FP4Moby(Moby *moby);

void ElectricTile_Update__FP4Mobyf(Moby *self, float dt)
{
    TileState *state = self->state;

    switch (self->mode) {
    case TILE_IDLE:
        if (SOUND_IsHandleValid__FUi(state->sound)) {
            SOUND_StopPositionalSound__FUib(state->sound, 0);
            state->sound = G_invalidSoundHandle;
            D_L07_0025B1B4.playing--;
        }
        break;
    case TILE_ON:
        if (!SOUND_IsHandleValid__FUi(state->sound) && D_L07_0025B1B4.playing < 10) {
            state->sound = SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(
                0x6DBE0EA3, 0xDF8EE9DC, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            if (SOUND_IsHandleValid__FUi(state->sound))
                D_L07_0025B1B4.playing++;
        } else if (state->sound != G_invalidSoundHandle && !SOUND_IsHandleValid__FUi(state->sound)) {
            state->sound = G_invalidSoundHandle;
            D_L07_0025B1B4.playing--;
        }
        ElectricTile_ShowSparks__FP4Moby(self);
        break;
    case TILE_DELAYED:
        if (--state->delay == 0)
            self->mode = TILE_ON;
        break;
    default:
        self->mode = TILE_IDLE;
        break;
    }
}
