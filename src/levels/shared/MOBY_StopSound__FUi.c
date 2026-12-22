/* MOBY_StopSound__FUi -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops a positional sound of a moby, when the handle is valid.
 */

extern void SOUND_StopPositionalSound__FUib(unsigned int sound, int immediate);

void MOBY_StopSound__FUi(unsigned int sound)
{
    if (sound != 0)
        SOUND_StopPositionalSound__FUib(sound, 1);
}
