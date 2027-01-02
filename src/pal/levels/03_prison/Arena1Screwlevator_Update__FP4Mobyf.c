/* Arena1Screwlevator_Update__FP4Mobyf -- 268 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Keeps the player outside the trigger and plays the moving sound while the screwlevator
 * has just been moved, and stops the sound once it stands still.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x0 */
    unsigned int word_04;           /* 0x4 */
} SOUND_ASSET_HANDLE;

typedef struct ScrewlevatorParams {
    void *skirt;                    /* 0x00 */
    void *trigger;                  /* 0x04 */
} ScrewlevatorParams;

typedef struct ScrewlevatorState {
    char pad_00[0x18];
    void *chunks[6];                /* 0x18 */
    int sound;                      /* 0x30 */
} ScrewlevatorState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x54 - 0x3C];
    ScrewlevatorParams *params;     /* 0x54 */
    ScrewlevatorState *state;       /* 0x58 */
    char pad_5C[0x70 - 0x5C];
    float idleTime;                 /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern SOUND_ASSET_HANDLE D_L03_003D5B20;
extern int G_invalidSoundHandle;
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *sound, const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);
extern void TRIGGER_ClampPointOutsideXZ__FPC7TriggerPfT1(void *trigger, float *x, float *z);

typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool IsZero(float value)
{
    Bool result;

    result.value = __builtin_fabsf(value) <= 0.00001f;
    return result;
}

void Arena1Screwlevator_Update__FP4Mobyf(Moby *self, float dt)
{
    ScrewlevatorParams *params = self->params;
    ScrewlevatorState *state = self->state;

    if (IsZero(self->idleTime).value) {
        if (!SOUND_IsHandleValid__FUi(state->sound)) {
            state->sound = SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L03_003D5B20, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        }
        TRIGGER_ClampPointOutsideXZ__FPC7TriggerPfT1(params->trigger, &g_pActivePlayer->pos.x, &g_pActivePlayer->pos.z);
    } else if (SOUND_IsHandleValid__FUi(state->sound)) {
        SOUND_StopPositionalSound__FUib(state->sound, 1);
        state->sound = G_invalidSoundHandle;
    }
    self->idleTime += 1.0f / 25.0f;
}
