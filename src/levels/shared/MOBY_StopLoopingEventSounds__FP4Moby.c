/* MOBY_StopLoopingEventSounds__FP4Moby -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the looping sounds attached to this moby, then clears the moby's
 * looping-sound flag bit.
 */

struct Moby;

extern void SOUND_StopLoopingSoundsWithUserPointer__FPvi(void *user, int flag);

struct Moby {
    char pad_00[0x64];
    unsigned int f_64;              /* 0x64 flags; bit 20 is the looping-sound flag */
};

void MOBY_StopLoopingEventSounds__FP4Moby(struct Moby *self)
{
    SOUND_StopLoopingSoundsWithUserPointer__FPvi(self, 1);
    self->f_64 &= 0xFFEFFFFF;
}
