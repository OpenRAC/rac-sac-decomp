/* MidgeAlarm_StartAlarm__FP4Moby -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the alarm: sets the visibility flag of group 1, gives the inverse of the
 * mask to the object and plays the sound.
 * The sound handle returned by MOBY_PlaySound is not used.
 */

typedef struct ApeObj {
    char pad_000[0x118];
    unsigned int groupMask;      /* 0x118 */
} ApeObj;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[6];
    ApeObj *object;                 /* 0x4C */
    char pad_50[0x14];
    int flags;                      /* 0x64 */
    char pad_68[0xC];
    unsigned short drawFlags;       /* 0x74 */
} Moby;

typedef struct SOUND_ASSET_HANDLE SOUND_ASSET_HANDLE;

extern SOUND_ASSET_HANDLE D_L19_003BF190;

extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group,
                                                 int flag);
extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby,
    const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int unk_4, float distance,
    unsigned char unk_6, int unk_7);

void MidgeAlarm_StartAlarm__FP4Moby(Moby *self)
{
    self->mode = 1;
    self->flags &= ~0x10;
    MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, 1, 1);
    self->object->groupMask = ~self->drawFlags;
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L19_003BF190, 1.0f, 1.0f, 1,
                                                          1.0f, 0, 0);
}
