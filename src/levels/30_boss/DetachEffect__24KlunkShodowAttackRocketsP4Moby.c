/* DetachEffect__24KlunkShodowAttackRocketsP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the rocket sound and detaches the effect from the moby.
 * The result of detaching the effect is not used.
 */

typedef struct Moby Moby;

typedef struct KlunkShodowAttackRockets {
    char pad_00[0x28];
    unsigned int sound;             /* 0x28 */
} KlunkShodowAttackRockets;

extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stopNow);
extern int DetachEffect__14EffectCallbackP4Moby(KlunkShodowAttackRockets *self, Moby *moby);

void DetachEffect__24KlunkShodowAttackRocketsP4Moby(KlunkShodowAttackRockets *self, Moby *moby)
{
    SOUND_StopPositionalSound__FUib(self->sound, 1);
    DetachEffect__14EffectCallbackP4Moby(self, moby);
}
