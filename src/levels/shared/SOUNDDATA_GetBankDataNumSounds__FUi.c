/* SOUNDDATA_GetBankDataNumSounds__FUi -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the sound count of one entry of the sound configuration table.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_000200.c.
 */

typedef struct { char pad00[0x4C]; int num_sounds; } Ent;
extern Ent g_soundConfigData[];

int SOUNDDATA_GetBankDataNumSounds__FUi(int index)
{
    return g_soundConfigData[index].num_sounds;
}
