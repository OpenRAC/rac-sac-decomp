/* OmniKeyForceField_Update__FP4Mobyf -- 592 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Per-frame update of the omni-key force field: hides it and its hum when the
 * target is far away, and animates the wall while it opens or closes.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00; /* 0x00 */
    unsigned int word_04; /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct ForceFieldState {
    char pad_00[0x64];
    int sound; /* 0x64 */
} ForceFieldState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos; /* 0x30 */
    char pad_3C[0x45 - 0x3C];
    unsigned char mode; /* 0x45 */
    char pad_46[0x58 - 0x46];
    ForceFieldState *state; /* 0x58 */
    char pad_5C[0x64 - 0x5C];
    int flags; /* 0x64 */
    char pad_68[0x77 - 0x68];
    unsigned char updateDistance; /* 0x77 */
} Moby;

extern void *D_L04_0028AAC4;
extern SOUND_ASSET_HANDLE D_L04_003D1500;
extern int G_invalidSoundHandle;

extern void OmniKeyForceField_UpdateState__FP4Moby(Moby *self);
extern void OmniKeyForceField_UpdateWallSize__FP4Moby(Moby *self);
extern void OmniKeyForceField_UpdateUVs__FP4Moby(Moby *self);
extern VEC3 *GAMETARGET_GetTargetPos__Fv(void);
extern void SetVisible__6ApeObjbT1(void *self, int visible, int recurse);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *h, const VEC3 *pos,
    float volume, float pitch, int a, float b, float c, float d);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);

static __inline__ float DistSqXZ(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

void OmniKeyForceField_Update__FP4Mobyf(Moby *self, float dt)
{
    ForceFieldState *state = self->state;
    float distSq;
    float volume;

    OmniKeyForceField_UpdateState__FP4Moby(self);

    switch (self->mode) {
    case 0:
        distSq = DistSqXZ(GAMETARGET_GetTargetPos__Fv(), &self->pos);
        if (distSq > self->updateDistance * self->updateDistance) {
            self->flags |= 0x20;
        } else {
            self->flags &= ~0x20;
        }
        if (D_L04_0028AAC4 != 0) {
            SetVisible__6ApeObjbT1(D_L04_0028AAC4, !(self->flags & 0x20), 0);
        }
        volume = 0.0f;
        if (distSq <= 900.0f) {
            volume = 1.0f;
        }
        if (!SOUND_IsHandleValid__FUi(state->sound)) {
            if (volume != 0.0f) {
                state->sound = SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
                    &D_L04_003D1500, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            }
        } else if (volume == 0.0f) {
            SOUND_StopPositionalSound__FUib(state->sound, 1);
            state->sound = G_invalidSoundHandle;
        }
        OmniKeyForceField_UpdateUVs__FP4Moby(self);
        break;
    case 1:
        if (D_L04_0028AAC4 != 0) {
            SetVisible__6ApeObjbT1(D_L04_0028AAC4, 0, 0);
        }
        OmniKeyForceField_UpdateWallSize__FP4Moby(self);
        OmniKeyForceField_UpdateUVs__FP4Moby(self);
        break;
    case 2:
        if (D_L04_0028AAC4 != 0) {
            SetVisible__6ApeObjbT1(D_L04_0028AAC4, 0, 0);
        }
        if (SOUND_IsHandleValid__FUi(state->sound)) {
            SOUND_StopPositionalSound__FUib(state->sound, 1);
            state->sound = G_invalidSoundHandle;
        }
        break;
    case 3:
        OmniKeyForceField_UpdateWallSize__FP4Moby(self);
        OmniKeyForceField_UpdateUVs__FP4Moby(self);
        break;
    }
}
