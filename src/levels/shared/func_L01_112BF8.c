/* func_L01_112BF8 -- 400 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Switches a door to another state: stops the sound that is still playing,
 * starts the opening or closing sound, or places the door fully open or fully
 * closed.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct UberDoorState {
    char pad_00[0xC];
    VEC3 closedPos;                         /* 0x0C */
    unsigned int sound;                     /* 0x18 */
    SOUND_ASSET_HANDLE openSound;           /* 0x1C */
    SOUND_ASSET_HANDLE closeSound;          /* 0x24 */
} UberDoorState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x9];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0x12];
    UberDoorState *state;                   /* 0x58 */
    char pad_5C[0x14];
    float openAmount;                       /* 0x70 */
} Moby;

enum {
    DOOR_OPENING = 2,
    DOOR_OPEN = 3,
    DOOR_CLOSING = 4,
    DOOR_CLOSED = 5
};

extern unsigned int G_invalidSoundHandle;

extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);
extern int SOUND_IsSoundAssetValid__FG18SOUND_ASSET_HANDLE(SOUND_ASSET_HANDLE *asset);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SOUND_ASSET_HANDLE *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern void UberDoor_GetOpenPos__FP4MobyP4VEC3(Moby *self, VEC3 *pos);
extern void UberDoor_Moved__FP4Moby(Moby *self);

static __inline__ int IsAssetValid(const SOUND_ASSET_HANDLE *asset)
{
    SOUND_ASSET_HANDLE copy = *asset;

    return SOUND_IsSoundAssetValid__FG18SOUND_ASSET_HANDLE(&copy);
}

static __inline__ void CopyVec3(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void func_L01_112BF8(Moby *self, unsigned int mode)
{
    UberDoorState *state = self->state;

    if (mode != self->mode) {
        if (SOUND_IsHandleValid__FUi(state->sound)) {
            SOUND_StopPositionalSound__FUib(state->sound, 1);
            state->sound = G_invalidSoundHandle;
        }
        switch (mode) {
        case DOOR_OPENING:
            if (!SOUND_IsHandleValid__FUi(state->sound)) {
                if (IsAssetValid(&state->openSound)) {
                    state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &state->openSound, 1.0f, 1.0f, 1, 1.0f, 0, 0);
                }
            }
            break;
        case DOOR_CLOSING:
            if (!SOUND_IsHandleValid__FUi(state->sound)) {
                if (IsAssetValid(&state->closeSound)) {
                    state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &state->closeSound, 1.0f, 1.0f, 1, 1.0f, 0, 0);
                }
            }
            break;
        case DOOR_OPEN:
            UberDoor_GetOpenPos__FP4MobyP4VEC3(self, &self->pos);
            UberDoor_Moved__FP4Moby(self);
            self->openAmount = 1.0f;
            break;
        case DOOR_CLOSED:
            CopyVec3(&self->pos, &state->closedPos);
            UberDoor_Moved__FP4Moby(self);
            self->openAmount = 0.0f;
            break;
        }
        self->mode = mode;
    }
}
