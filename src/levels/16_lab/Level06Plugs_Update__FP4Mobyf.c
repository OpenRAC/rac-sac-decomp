/* Level06Plugs_Update__FP4Mobyf -- 776 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Once the watched moby is gone, slides the plugs smoothly from their start to
 * their end position, then stops the sound and removes the trigger.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float progress;                 /* 0x70 */
} Moby;

typedef struct PlugsParams {
    Moby *watched;                  /* 0x00 */
    void *curve;                    /* 0x04 */
    float speed;                    /* 0x08 */
    void *trigger;                  /* 0x0C */
    Moby *triggerOwner;             /* 0x10 */
} PlugsParams;

typedef struct PlugsState {
    char pad_00[0x18];
    VEC3 end;                       /* 0x18 */
    VEC3 start;                     /* 0x24 */
    unsigned int sound;             /* 0x30 */
} PlugsState;

extern SOUND_ASSET_HANDLE D_L16_003BCA80;

extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
    Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int follow,
    float distance, unsigned char channel, int flag);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern void TriggerCollection_Remove__FP4MobyP7Trigger(Moby *owner, void *trigger);
extern void MOBY_Moved__FP4Moby(Moby *moby);

/* Eases from one value to the other, flat at both ends. */
static __inline__ float SmoothStep(const float *from, const float *to, float t)
{
    float t2;

    if (t <= 0.0001f)
        return *from;
    if (t >= 0.999f)
        return *to;
    t2 = t * t;
    return (*to - *from) * (t2 * -2.0f * t + t2 * 3.0f) + *from;
}

static __inline__ void SmoothStepVec(VEC3 *out, const VEC3 *from, const VEC3 *to, float t)
{
    out->x = SmoothStep(&from->x, &to->x, t);
    out->y = SmoothStep(&from->y, &to->y, t);
    out->z = SmoothStep(&from->z, &to->z, t);
}

static __inline__ void CopyVec(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ int IsNearlyEqual(float a, float b)
{
    return __builtin_fabsf(a - b) <= 0.00001f;
}

void Level06Plugs_Update__FP4Mobyf(Moby *self, float dt)
{
    PlugsParams *params = self->params;
    PlugsState *state = self->state;
    unsigned char arrived;

    switch (self->phase) {
    case 0:
        if (!(params->watched->flags & 1)) {
            state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
                self, &D_L16_003BCA80, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            self->phase = 1;
        }
        break;
    case 1:
        self->progress += params->speed;
        if (self->progress > 1.0f)
            self->progress = 1.0f;
        SmoothStepVec(&self->pos, &state->start, &state->end, self->progress);
        arrived = IsNearlyEqual(self->progress, 1.0f);
        if (arrived) {
            MOBY_StopSound__FUi(state->sound);
            CopyVec(&self->pos, &state->end);
            self->progress = 1.0f;
            self->mode = 2;
            if (params->trigger != 0)
                TriggerCollection_Remove__FP4MobyP7Trigger(params->triggerOwner, params->trigger);
        }
        MOBY_Moved__FP4Moby(self);
        break;
    }
}
