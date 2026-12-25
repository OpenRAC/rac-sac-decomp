/* Arena3FlippyFloor_Flip__FP4Moby -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a flip of the floor with its sound, unless the low four flag bits of the linked
 * moby are 1.
 */

typedef struct Moby Moby;

typedef struct FlippyFloorParams {
    Moby *rider;                    /* 0x00 */
} FlippyFloorParams;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    FlippyFloorParams *params;      /* 0x54 */
    char pad_58[0xC];
    unsigned int flags;             /* 0x64 */
};

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

extern const SOUND_ASSET_HANDLE D_L14_003D5870;
extern void Arena3FlippyFloor_ResetMobyToFlip__FP4Moby(Moby *self);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int follow, float range, unsigned char a, int b);

void Arena3FlippyFloor_Flip__FP4Moby(Moby *self)
{
    if ((self->params->rider->flags & 0xF) != 1) {
        Arena3FlippyFloor_ResetMobyToFlip__FP4Moby(self);
        self->mode = 1;
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L14_003D5870, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    }
}
