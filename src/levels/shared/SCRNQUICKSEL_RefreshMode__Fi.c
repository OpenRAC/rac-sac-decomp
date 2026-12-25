/* SCRNQUICKSEL_RefreshMode__Fi -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the quick-select screen up for the given mode: mode 4 is kept and shown
 * with style 2, any other one clears both.
 */

typedef struct QuickSelectState {
    char pad_00[0x28];
    int style;                  /* 0x28 */
    int mode;                   /* 0x2C */
} QuickSelectState;

extern QuickSelectState D_L01_003A9228;

void SCRNQUICKSEL_RefreshMode__Fi(int mode)
{
    if (mode == 4) {
        D_L01_003A9228.style = 2;
        D_L01_003A9228.mode = mode;
    } else {
        D_L01_003A9228.mode = -1;
        D_L01_003A9228.style = 0;
    }
}
