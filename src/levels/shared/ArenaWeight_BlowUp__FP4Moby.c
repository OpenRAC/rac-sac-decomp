/* ArenaWeight_BlowUp__FP4Moby -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows an arena weight up: emits its firecracker effect, stops the sound of its flight and
 * plays the one of the blast. The result of the call that plays it is dropped.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned char pad_00[8];        /* 0x00 */
} SOUND_ASSET_HANDLE;

typedef struct Moby Moby;

typedef struct WeightState {
    Moby *dispenser;                /* 0x00 */
    float targetHeight;             /* 0x04 */
    float unk_08;                   /* 0x08 */
    float unk_0C;                   /* 0x0C */
    float unk_10;                   /* 0x10 */
    VEC3 direction;                 /* 0x14 */
    float flightTime;               /* 0x20 */
    float angle;                    /* 0x24 */
    char pad_28[0x18];
    int sound;                      /* 0x40 */
} WeightState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    WeightState *state;             /* 0x58 */
};

extern int D_L14_002951F0;
extern SOUND_ASSET_HANDLE D_L14_003D8588;
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int effect, const VEC3 *pos);
extern void MOBY_StopSound__FUi(unsigned int sound);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *self, const SOUND_ASSET_HANDLE *sound,
    float volume, float pitch, int follow, float range, unsigned char priority, int flags);

void ArenaWeight_BlowUp__FP4Moby(Moby *self)
{
    WeightState *state = self->state;

    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(D_L14_002951F0, &self->pos);
    MOBY_StopSound__FUi(state->sound);
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L14_003D8588, 1.0f, 1.0f, 1, 1.0f, 0, 0);
}
