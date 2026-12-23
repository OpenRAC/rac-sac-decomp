/* TieTypeSound_Update__FP4Mobyf -- 652 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays a looping positional sound on every visible tie of a type that is near
 * the camera, and stops the sounds of the ties that are out of range.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct Tie {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x24];
    unsigned char visBit;           /* 0x60 */
    char pad_61;
    unsigned char extraCount;       /* 0x62 */
    char pad_63;
    char extra[1][8];               /* 0x64 */
} Tie;

typedef struct TieType {
    char pad_00[0x10];
    Tie *ties;                      /* 0x10 */
    unsigned int tieCount;          /* 0x14 */
} TieType;

typedef struct TieLink {
    char pad_00[0x40];
    TieType *type;                  /* 0x40 */
} TieLink;

typedef struct SoundParams {
    TieLink *tie;                   /* 0x00 */
    char pad_04[0x08];
    float rangeSquared;             /* 0x0C */
} SoundParams;

typedef struct TieSound {
    unsigned int handle;            /* 0x00 */
    Tie *tie;                       /* 0x04 */
} TieSound;

typedef struct SoundState {
    TieSound sounds[8];             /* 0x00 */
    unsigned int count;             /* 0x40 */
    SOUND_ASSET_HANDLE asset;       /* 0x44 */
} SoundState;

typedef struct Moby {
    char pad_00[0x54];
    SoundParams *params;            /* 0x54 */
    SoundState *state;              /* 0x58 */
} Moby;

extern unsigned char g_cam_HasBeenUpdated;
extern float g_cam_worldMat[4][4];

extern unsigned long LEVEL_GetVisMask__Fv(void);
extern int SOUND_IsDone__FUi(unsigned int handle);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);
extern unsigned int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *asset,
    const VEC3 *pos, float volume, float pitch, int loop, float b, float c, float d);

static __inline__ float (*GetCameraMatrix(void))[4]
{
    return g_cam_HasBeenUpdated ? g_cam_worldMat : 0;
}

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static __inline__ int HasSound(SoundState *state, Tie *tie)
{
    unsigned int i;
    int found = 0;

    for (i = 0; i < state->count; i++) {
        if (state->sounds[i].tie == tie) {
            found = 1;
            break;
        }
    }
    return found;
}

static __inline__ unsigned int GetTieSize(const Tie *tie)
{
    return tie->extraCount * 8 + 0x64;
}

void TieTypeSound_Update__FP4Mobyf(Moby *self, float dt)
{
    SoundParams *params = self->params;
    SoundState *state = self->state;
    float (*camera)[4] = GetCameraMatrix();

    if (camera != 0) {
        VEC3 *eye = (VEC3 *)camera[3];
        TieType *type = params->tie->type;
        Tie *tie = type->ties;
        unsigned int i;

        for (i = 0; i < type->tieCount; i++) {
            if ((1 << tie->visBit) & LEVEL_GetVisMask__Fv()) {
                if (!(DistanceSquared(&tie->pos, eye) > params->rangeSquared)) {
                    if (!HasSound(state, tie)) {
                        TieSound *sound = &state->sounds[state->count];

                        sound->handle = SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&state->asset, &tie->pos,
                            1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
                        if (SOUND_IsHandleValid__FUi(sound->handle)) {
                            sound->tie = tie;
                            state->count++;
                        }
                    }
                }
            }
            tie = (Tie *)((char *)tie + GetTieSize(tie));
        }
        for (i = 0; i < state->count; i++) {
            TieSound *sound = &state->sounds[i];

            if (SOUND_IsDone__FUi(sound->handle)
                || DistanceSquared(&sound->tie->pos, eye) > params->rangeSquared) {
                TieSound *last;

                SOUND_StopPositionalSound__FUib(sound->handle, 1);
                last = &state->sounds[--state->count];
                sound->tie = last->tie;
                sound->handle = last->handle;
                i--;
            }
        }
    }
}
