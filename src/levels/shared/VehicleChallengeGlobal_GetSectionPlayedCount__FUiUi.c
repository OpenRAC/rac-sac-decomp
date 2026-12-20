/* VehicleChallengeGlobal_GetSectionPlayedCount__FUiUi -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up a per-section record and returns a global flag for the given slot.
 */

typedef struct {
    int pad_00;
    int flags;          /* 0x04 */
    char pad_08[0x10];  /* 0x08..0x17 */
} SectionEntry;         /* size 0x18 */

extern SectionEntry D_L01_002B4F40[];
extern int func_L01_163900(int);
extern int GLOBAL_GetFlag__FUiUc(int, unsigned char);

int VehicleChallengeGlobal_GetSectionPlayedCount__FUiUi(int slot, int section)
{
    int idx = func_L01_163900(section);
    return GLOBAL_GetFlag__FUiUc(D_L01_002B4F40[idx].flags + slot, 0xFF);
}
