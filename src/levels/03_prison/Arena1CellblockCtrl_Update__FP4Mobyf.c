/* Arena1CellblockCtrl_Update__FP4Mobyf -- 720 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the cellblock elevator: keeps the pitch of its sound with the speed,
 * counts the floors passed, and on arrival snaps to the floor with a crash
 * and a camera shake.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct CellblockState {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
    int floorsLeft;                 /* 0x14 */
    unsigned char floor;            /* 0x18, from 1 to 3 */
    unsigned char up;               /* 0x19 */
    float offset;                   /* 0x1C */
    char pad_20[0xC];
    float travel;                   /* 0x2C */
    float floorOffset[3];           /* 0x30 */
    int sound;                      /* 0x3C */
} CellblockState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    CellblockState *state;          /* 0x58 */
} Moby;

/* The height of one floor. */
#define FLOOR_HEIGHT 19.988f

typedef struct SOUND_ASSET_HANDLE {
    unsigned int bank;              /* 0x00 */
    unsigned int id;                /* 0x04 */
} SOUND_ASSET_HANDLE;

extern int G_invalidSoundHandle;
extern SOUND_ASSET_HANDLE D_L03_003D5AE8;

extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_SetPitchScale__FUif(unsigned int handle, float pitch);
extern void SOUND_SetUserPitchVolumePan__FUifff(unsigned int handle, float pitch, float volume, float pan);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *sound,
    const VEC3 *pos, float volume, float pitch, int flag, float a, float b, float c);
extern void CAMSHAKE_EmitRadialForce__FPC4VEC3ffffff(const VEC3 *pos, float a, float b, float c, float d, float e,
    float f);
extern void Arena1CellblockCtrl_UpdateArenaSet__FP4Mobyf(Moby *self, float dt);
extern void Arena1CellblockCtrl_CalcElevatorSpeed__FP4Moby(Moby *self);

static __inline__ float Remap(float x, float fromLow, float fromHigh, float toLow, float toHigh)
{
    return (x - fromLow) * (toHigh - toLow) / (fromHigh - fromLow) + toLow;
}

void Arena1CellblockCtrl_Update__FP4Mobyf(Moby *self, float dt)
{
    CellblockState *state = self->state;

    if (SOUND_IsHandleValid__FUi(state->sound)) {
        float pitch = Remap(state->speed, 0.3f, 2.0f, 0.1f, 1.0f);

        SOUND_SetPitchScale__FUif(state->sound, pitch);
        SOUND_SetUserPitchVolumePan__FUifff(state->sound, pitch, 1.0f, 0.0f);
    }
    Arena1CellblockCtrl_UpdateArenaSet__FP4Mobyf(self, dt);
    switch (self->mode) {
    case 0:
        break;
    case 2:
        Arena1CellblockCtrl_CalcElevatorSpeed__FP4Moby(self);
        state->travel += state->speed;
        if (state->travel > FLOOR_HEIGHT) {
            state->floorsLeft--;
            state->travel -= FLOOR_HEIGHT;
            if (state->up) {
                state->floor++;
            } else {
                state->floor--;
            }
            if (state->floor > 3) {
                state->floor = 1;
            } else if (state->floor == 0) {
                state->floor = 3;
            }
        }
        if (state->up) {
            state->offset -= state->speed;
        } else {
            state->offset += state->speed;
        }
        if (state->floorsLeft == 0) {
            state->travel = 3.0f * FLOOR_HEIGHT - state->travel;
            self->mode = 1;
        }
        break;
    case 1:
        Arena1CellblockCtrl_CalcElevatorSpeed__FP4Moby(self);
        state->travel -= state->speed;
        if (state->up) {
            state->offset -= state->speed;
        } else {
            state->offset += state->speed;
        }
        if (state->travel <= 0.0f) {
            state->offset = state->floorOffset[state->floor - 1];
            state->travel = 0.0f;
            self->mode = 0;
            if (SOUND_IsHandleValid__FUi(state->sound)) {
                SOUND_StopPositionalSound__FUib(state->sound, 1);
                state->sound = G_invalidSoundHandle;
            }
            SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L03_003D5AE8, 0, 1.0f, 1.0f, 1,
                1.0f, 1.0f, 1.0f);
            CAMSHAKE_EmitRadialForce__FPC4VEC3ffffff((const VEC3 *)&self->matrix.row[3], 2500.0f, 10000.0f, 100.0f,
                12.0f, 15.0f, 2.0f);
        }
        break;
    }
}
