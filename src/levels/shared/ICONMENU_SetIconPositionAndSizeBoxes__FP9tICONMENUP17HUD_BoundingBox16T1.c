/* ICONMENU_SetIconPositionAndSizeBoxes__FP9tICONMENUP17HUD_BoundingBox16T1 -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the first bounding box into the menu, and the second one (or a copy
 * of the first when no second box is given) into the following slot.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_01_0D8280.c.
 */

typedef struct HUD_BoundingBox16 {
    int x0;
    int y0;
    int x1;
    int y1;
} __attribute__((packed)) HUD_BoundingBox16;

typedef struct tICONMENU {
    unsigned char pad000[0x30];
    HUD_BoundingBox16 b0;         /* 0x30 */
    HUD_BoundingBox16 b1;         /* 0x40 */
} __attribute__((packed)) tICONMENU;

void ICONMENU_SetIconPositionAndSizeBoxes__FP9tICONMENUP17HUD_BoundingBox16T1(
    tICONMENU *self,
    HUD_BoundingBox16 *a,
    HUD_BoundingBox16 *b_in)
{
    self->b0 = *a;
    if (!b_in)
        self->b1 = *a;
    else
        self->b1 = *b_in;
}
