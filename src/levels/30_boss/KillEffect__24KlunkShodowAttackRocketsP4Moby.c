/* KillEffect__24KlunkShodowAttackRocketsP4Moby -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the rocket sound.
 */

typedef struct Moby Moby;

typedef struct KlunkShodowAttackRockets {
    char pad_00[0x28];
    unsigned int sound;             /* 0x28 */
} KlunkShodowAttackRockets;

extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stopNow);

void KillEffect__24KlunkShodowAttackRocketsP4Moby(KlunkShodowAttackRockets *self, Moby *moby)
{
    SOUND_StopPositionalSound__FUib(self->sound, 1);
}
