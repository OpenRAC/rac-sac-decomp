/* HingedDoor_Update__FP4Mobyf -- 752 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Slides the door and its hinge between the low and high heights with an eased
 * motion, and slams with a sound and a camera shake at either end. The door lets
 * go of its hinge once the hinge has been destroyed.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float progress;                 /* 0x70 */
} Moby;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct HingedDoorParams {
    Moby *hinge;                    /* 0x00 */
} HingedDoorParams;

typedef struct HingedDoorState {
    char pad_00[0x18];
    float lowHeight;                /* 0x18 */
    float highHeight;               /* 0x1C */
} HingedDoorState;

extern SOUND_ASSET_HANDLE D_L29_003C1280;
extern void HingedDoor_Moved__FP4Moby(Moby *self);
extern void DoorHinge_SetYPos__FP4Mobyf(Moby *hinge, float y);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound,
    float volume, float pitch, int positional, float distance, unsigned char channel, int looping);
extern void CAMSHAKE_RadialImpulse__FPC4VEC3fffff(const VEC3 *center, float inner, float outer,
    float strength, float frequency, float duration);

/* The height of the door, eased from low to high as t goes from 0 to 1. */
static __inline__ float HeightAt(const HingedDoorState *state, float t)
{
    float t2;

    if (t <= 0.0001f)
        return state->lowHeight;
    if (t >= 0.999f)
        return state->highHeight;
    t2 = t * t;
    return (state->highHeight - state->lowHeight) * (t2 * -2.0f * t + t2 * 3.0f) + state->lowHeight;
}

static __inline__ void Slam(Moby *self)
{
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L29_003C1280, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    CAMSHAKE_RadialImpulse__FPC4VEC3fffff(&self->pos, 64.0f, 225.0f, 100.0f, 12.0f, 15.0f);
}

void HingedDoor_Update__FP4Mobyf(Moby *self, float dt)
{
    HingedDoorState *state = self->state;
    HingedDoorParams *params = self->params;

    if (self->mode == 0) {
        if ((params->hinge->flags & 1) == 0) {
            params->hinge = 0;
            self->mode = 4;
        }
    } else if (self->mode == 1) {
        self->progress += 1.0f / 25.0f;
        self->pos.y = HeightAt(state, self->progress);
        HingedDoor_Moved__FP4Moby(self);
        DoorHinge_SetYPos__FP4Mobyf(params->hinge, self->pos.y);
        if (self->progress >= 1.0f) {
            self->progress = 1.0f;
            self->mode = 2;
            params->hinge->mode = 1;
            Slam(self);
        }
    } else if (self->mode == 2) {
        if ((params->hinge->flags & 1) == 0) {
            params->hinge = 0;
            self->mode = 3;
        }
    } else if (self->mode == 3) {
        self->progress -= 1.0f / 25.0f;
        self->pos.y = HeightAt(state, self->progress);
        HingedDoor_Moved__FP4Moby(self);
        if (self->progress <= 0.0f) {
            self->mode = 4;
            Slam(self);
        }
    }
}
