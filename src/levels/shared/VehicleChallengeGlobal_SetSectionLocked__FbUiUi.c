/* VehicleChallengeGlobal_SetSectionLocked__FbUiUi -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets or clears the lock bit of one section of a vehicle challenge
 * in the global flags; the stored bit is set when the section is unlocked.
 */

typedef struct VehicleSectionEntry {
    int id;                     /* 0x00 */
    int playedFlag;             /* 0x04 */
    unsigned int unlockedFlag;  /* 0x08 */
    char pad_0C[0xC];
} VehicleSectionEntry;

extern VehicleSectionEntry D_L01_002B4F40[];
extern int func_L01_163900(unsigned int value);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);

void VehicleChallengeGlobal_SetSectionLocked__FbUiUi(int locked, unsigned int section, unsigned int level)
{
    int index = func_L01_163900(level);

    GLOBAL_SetFlagBit__FUiUcUc(D_L01_002B4F40[index].unlockedFlag, !locked, section);
}
