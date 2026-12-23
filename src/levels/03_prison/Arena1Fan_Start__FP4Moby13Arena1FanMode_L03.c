/* Arena1Fan_Start__FP4Moby13Arena1FanMode -- 348 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the fan in the given mode: collecting enemies, sucking them in with a
 * vortex or blowing. A fan already running in another mode is wound down first.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;   /* 0x00 */
    unsigned int word_04;   /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct FanSounds {
    SOUND_ASSET_HANDLE start;    /* 0x00 */
    SOUND_ASSET_HANDLE field_08; /* 0x08 */
    SOUND_ASSET_HANDLE blowLoop; /* 0x10 */
    SOUND_ASSET_HANDLE suckLoop; /* 0x18 */
} FanSounds;

typedef struct VortexData {
    char pad_00[0x2FC];
} VortexData;

typedef struct TornadoConfig TornadoConfig;

typedef struct FanState {
    char pad_00[0x1C];
    VortexData vortex;      /* 0x1C */
    int loopSound;          /* 0x318 */
} FanState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;               /* 0x30 */
    char pad_3C[0x45 - 0x3C];
    unsigned char mode;     /* 0x45 */
    unsigned char phase;    /* 0x46 */
    char pad_47[0x58 - 0x47];
    FanState *state;        /* 0x58 */
} Moby;

extern FanSounds D_L03_003D5B00;
extern const TornadoConfig D_L03_002949E8;
extern int G_invalidSoundHandle;

extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *sound, const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);
extern void Arena1Fan_CollectEnemies__FP4Moby(Moby *self);
extern void Arena1Fan_BlowEffect__FP4Moby(Moby *self);
extern void SuckCannonVortex_Init__FP4MobyP10VortexDataPC4VEC3PC13TornadoConfigb(Moby *self, VortexData *vortex, const VEC3 *pos, const TornadoConfig *config, int flag);

void Arena1Fan_Start__FP4Moby13Arena1FanMode(Moby *self, int fanMode)
{
    FanState *state = self->state;

    if (fanMode == 2) {
        self->phase = fanMode;
        self->mode = 5;
        Arena1Fan_CollectEnemies__FP4Moby(self);
    } else if (self->mode != 0) {
        if (self->phase != fanMode) {
            self->mode = 4;
            if (SOUND_IsHandleValid__FUi(state->loopSound)) {
                SOUND_StopPositionalSound__FUib(state->loopSound, 1);
                state->loopSound = G_invalidSoundHandle;
            }
        }
    } else {
        SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L03_003D5B00.start, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        self->phase = fanMode;
        self->mode = 1;
        if (fanMode == 1 || fanMode == 2) {
            SuckCannonVortex_Init__FP4MobyP10VortexDataPC4VEC3PC13TornadoConfigb(self, &state->vortex, &self->pos, &D_L03_002949E8, 1);
            state->loopSound = SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L03_003D5B00.suckLoop, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        } else {
            Arena1Fan_BlowEffect__FP4Moby(self);
            state->loopSound = SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L03_003D5B00.blowLoop, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        }
    }
}
