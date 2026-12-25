/* HUD3DHEALTHBAR_Init__Fv -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Marks all eight 3D health bars as unused.
 */

typedef struct {
    char pad_00[0x14];
    int state;              /* 0x14, 0 when unused */
    char pad_18[0x10];
} HealthBar3D;              /* 0x28 */

extern HealthBar3D D_L01_003AA710[8];

void HUD3DHEALTHBAR_Init__Fv(void)
{
    unsigned int i;

    for (i = 0; i < 8; i++) {
        D_L01_003AA710[i].state = 0;
    }
}
