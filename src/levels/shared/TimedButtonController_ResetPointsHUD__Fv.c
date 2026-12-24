/* TimedButtonController_ResetPointsHUD__Fv -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the multiplier's animation and frees every scrolling text.
 */

typedef struct ScrollingTextNode {
    char pad_00[0x28];
    unsigned char active; /* 0x28 */
    char pad_29[0x3];
} ScrollingTextNode;

extern float D_L02_0034941C;
extern ScrollingTextNode D_L02_00348CE8[8];

void TimedButtonController_ResetPointsHUD__Fv(void)
{
    unsigned int i;

    D_L02_0034941C = 1.0f;
    for (i = 0; i < 8; i++) {
        D_L02_00348CE8[i].active = 0;
    }
}
