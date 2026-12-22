/* DetachEffect__14HoloMonocleAimP4Moby -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the moby back the visibility flag it had before the holo-monocle was aimed at
 * it, then detaches the effect.
 */

typedef struct HoloMonocleAim {
    char pad_00[0x10];
    unsigned char savedFlag;        /* 0x10 */
} HoloMonocleAim;

typedef struct Moby {
    char pad_00[0x64];
    unsigned int flags;             /* 0x64 */
} Moby;

extern int DetachEffect__14EffectCallbackP4Moby(HoloMonocleAim *self, Moby *moby);

void DetachEffect__14HoloMonocleAimP4Moby(HoloMonocleAim *self, Moby *moby)
{
    moby->flags = (moby->flags & ~0x40000) | ((self->savedFlag & 1) << 18);
    DetachEffect__14EffectCallbackP4Moby(self, moby);
}
