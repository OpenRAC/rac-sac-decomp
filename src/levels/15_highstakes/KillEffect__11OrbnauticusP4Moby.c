/* KillEffect__11OrbnauticusP4Moby -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the effect's positional sound immediately and clears the effect's
 * active word.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_01_130058.c.
 */

typedef struct Moby Moby;

typedef struct Orbnauticus {
    char pad_00[0x18];
    unsigned int sound;     /* 0x18 */
    int active;             /* 0x1C */
} Orbnauticus;

extern void SOUND_StopPositionalSound__FUib(unsigned int sound, int immediate);

void KillEffect__11OrbnauticusP4Moby(Orbnauticus *self, Moby *moby)
{
    SOUND_StopPositionalSound__FUib(self->sound, 1);
    self->active = 0;
}
