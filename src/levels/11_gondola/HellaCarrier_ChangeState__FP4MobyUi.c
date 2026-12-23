/* HellaCarrier_ChangeState__FP4MobyUi -- 332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the carrier into a new state: waiting at the start of its path, flying with
 * its engine sound, or opening.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct Curve {
    char pad_00[4];
    VEC4 *points;                   /* 0x04 */
    char pad_08[0xE];
    unsigned char type;             /* 0x16 */
} Curve;

typedef struct HellaCarrierParams {
    Curve *path;                    /* 0x00 */
} HellaCarrierParams;

typedef struct HellaCarrierState {
    char pad_00[0x48];
    unsigned int count;             /* 0x48 */
    char pad_4C[0x44];
    unsigned char unk_90;           /* 0x90 */
    char pad_91[3];
    int sound;                      /* 0x94 */
} HellaCarrierState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    HellaCarrierParams *params;     /* 0x54 */
    HellaCarrierState *state;       /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
    char pad_68[8];
    float unk_70;                   /* 0x70 */
} Moby;

typedef struct SoundHandle {
    int value;                      /* 0x00 */
} SoundHandle;

extern SoundHandle G_invalidSoundHandle;
extern SOUND_ASSET_HANDLE g_hellaCarrier_soundHandles[];
extern void MOBY_StopSound__FUi(unsigned int handle);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float time);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend,
    int loop, int restart, float start);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby,
    const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int positional, float distance,
    unsigned char channel, int unk);

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void HellaCarrier_ChangeState__FP4MobyUi(Moby *self, unsigned int mode)
{
    HellaCarrierParams *params = self->params;
    HellaCarrierState *state = self->state;

    switch (mode) {
    case 0:
        MOBY_StopSound__FUi(state->sound);
        state->sound = G_invalidSoundHandle.value;
        MOBY_SnapMobyAnim__FP4MobyUif(self, 0, 0.0f);
        self->flags |= 0x20;
        state->unk_90 = 0;
        state->count = 0;
        CopyVector(&self->pos, (VEC3 *)&params->path->points[0]);
        break;
    case 1:
        self->flags &= ~0x20;
        if (state->sound == G_invalidSoundHandle.value)
            state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self,
                &g_hellaCarrier_soundHandles[0], 1.0f, 1.0f, 1, 1.0f, 0, 0);
        break;
    case 2:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0, 0.125f, 0, 1, 0.0f);
        self->unk_70 = 2.0f;
        break;
    }
    self->mode = mode;
}
