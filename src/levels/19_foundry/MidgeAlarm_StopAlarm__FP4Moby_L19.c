/* MidgeAlarm_StopAlarm__FP4Moby -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Switches the alarm off: restores the idle colour, sets a flag and the visibility mask bit of
 * group 1, and gives the inverse of the mask to the object.
 */

typedef struct ApeObj {
    char pad_000[0x118];
    unsigned int hiddenGroups;      /* 0x118 */
} ApeObj;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[6];
    ApeObj *object;                 /* 0x4C */
    char pad_50[0x14];
    unsigned int flags;             /* 0x64 */
    unsigned int glowColor;         /* 0x68 */
    char pad_6C[8];
    unsigned short drawFlags;       /* 0x74 */
} Moby;

extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group, int flag);

void MidgeAlarm_StopAlarm__FP4Moby(Moby *self)
{
    self->mode = 0;
    self->glowColor = 0xFF5555BB;
    self->flags |= 0x10;
    MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, 1, 0);
    self->object->hiddenGroups = ~self->drawFlags;
}
