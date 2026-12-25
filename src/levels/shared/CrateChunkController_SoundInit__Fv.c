/* CrateChunkController_SoundInit__Fv -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the two sound fields of the crate chunk controller: the sound is inactive and
 * its countdown starts at the largest int.
 */

typedef struct CrateChunkTroupe {
    char pad_00[0x310];
    int soundActive;            /* 0x310 */
    int soundDelay;             /* 0x314 */
} CrateChunkTroupe;

extern CrateChunkTroupe g_crateChunkController;

void CrateChunkController_SoundInit__Fv(void)
{
    g_crateChunkController.soundActive = 0;
    g_crateChunkController.soundDelay = 0x7FFFFFFF;
}
