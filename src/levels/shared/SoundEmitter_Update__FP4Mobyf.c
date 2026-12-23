/* SoundEmitter_Update__FP4Mobyf -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the sound while the player is inside the emitter's trigger and stops
 * it once the player has left.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct SoundEmitterState {
    SOUND_ASSET_HANDLE sound;       /* 0x00 */
    unsigned int handle;            /* 0x08 */
} SoundEmitterState;

typedef struct SoundEmitterParams {
    char pad_00[8];
    const void *trigger;            /* 0x08 */
} SoundEmitterParams;

typedef struct Moby {
    char pad_00[0x54];
    SoundEmitterParams *params;     /* 0x54 */
    SoundEmitterState *state;       /* 0x58 */
} Moby;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;

extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const VEC3 *point);
extern int SOUND_IsDone__FUi(unsigned int handle);
extern int SoundEmitter_StartSound__FP4Moby(Moby *moby);
extern void SoundEmitter_StopSound__FP4Moby(Moby *moby);

void SoundEmitter_Update__FP4Mobyf(Moby *moby, float dt)
{
    SoundEmitterParams *params = moby->params;
    SoundEmitterState *state = moby->state;
    int inside = TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &g_pActivePlayer->pos);

    if (SOUND_IsDone__FUi(state->handle)) {
        if (inside) {
            SoundEmitter_StartSound__FP4Moby(moby);
        }
    } else if (!inside) {
        SoundEmitter_StopSound__FP4Moby(moby);
    }
}
