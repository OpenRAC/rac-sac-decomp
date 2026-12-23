/* JumpPad_Update__FP4Mobyf -- 452 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs an active jump pad while the target is near and starts or stops its
 * looping sound by distance. An inactive pad is switched on once the object
 * it waits for is gone.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct Moby Moby;

typedef struct {
    char pad_00[8];
    Moby *blocker; /* 0x08 */
} JumpPadParams;

typedef struct {
    char pad_00[0xC];
    unsigned int sound; /* 0x0C */
} JumpPadState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;              /* 0x30 */
    char pad_3C[9];
    unsigned char mode;    /* 0x45 */
    char pad_46[0xE];
    JumpPadParams *params; /* 0x54 */
    JumpPadState *state;   /* 0x58 */
    char pad_5C[8];
    unsigned int flags;    /* 0x64 */
};

extern SOUND_ASSET_HANDLE D_L04_003D0A98;
extern unsigned int G_invalidSoundHandle;
extern const VEC3 *GAMETARGET_GetTargetPos__Fv(void);
extern void func_L04_0FC600(Moby *self);
extern void func_L04_0FC408(Moby *self);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern int SOUND_IsSoundAssetValid__FG18SOUND_ASSET_HANDLE(SOUND_ASSET_HANDLE *asset);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *asset, float volume, float pitch, int b, float dist, unsigned char c, int d);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop);
extern void JumpPad_Activate__FP4Moby(Moby *self);

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

static __inline__ int ShouldPlay(SOUND_ASSET_HANDLE asset, float dist2, float maxDist2)
{
    return SOUND_IsSoundAssetValid__FG18SOUND_ASSET_HANDLE(&asset) && dist2 <= maxDist2;
}

void JumpPad_Update__FP4Mobyf(Moby *self, float dt)
{
    JumpPadParams *params = self->params;
    JumpPadState *state = self->state;

    if (self->mode == 1) {
        float dist2 = DistanceSquared(GAMETARGET_GetTargetPos__Fv(), &self->pos);

        if (dist2 < 576.0f) {
            func_L04_0FC600(self);
        }
        func_L04_0FC408(self);
        if (!SOUND_IsHandleValid__FUi(state->sound)) {
            unsigned char play = ShouldPlay(D_L04_003D0A98, dist2, 225.0f);

            if (play) {
                state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L04_003D0A98, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            }
        } else if (dist2 >= 625.0f) {
            SOUND_StopPositionalSound__FUib(state->sound, 0);
            state->sound = G_invalidSoundHandle;
        }
    } else if (self->mode == 2 || self->mode == 0) {
        if (params->blocker != 0 && !(params->blocker->flags & 1)) {
            JumpPad_Activate__FP4Moby(self);
            params->blocker = 0;
        }
    }
}
