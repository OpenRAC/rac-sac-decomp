/* DetachEffect__11OrbnauticusP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the sound of the effect and detaches it from the moby.
 * The result of the detach call is not used.
 */

struct Moby;

typedef struct Orbnauticus {
    char pad_00[0x18];
    unsigned int sound; /* 0x18 */
} Orbnauticus;

extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);
extern int DetachEffect__14EffectCallbackP4Moby(Orbnauticus *self, struct Moby *moby);

void DetachEffect__11OrbnauticusP4Moby(Orbnauticus *self, struct Moby *moby)
{
    SOUND_StopPositionalSound__FUib(self->sound, 1);
    DetachEffect__14EffectCallbackP4Moby(self, moby);
}
