/* HUD3DHEALTHBAR_Remove__FUi -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Marks one 3D health bar as unused.
 */

typedef struct {
    char pad_00[0x14];
    int state;              /* 0x14, 0 when unused */
    char pad_18[0x10];
} HealthBar3D;              /* 0x28 */

extern HealthBar3D D_L01_003AA710[8];

void HUD3DHEALTHBAR_Remove__FUi(unsigned int index)
{
    D_L01_003AA710[index].state = 0;
}
