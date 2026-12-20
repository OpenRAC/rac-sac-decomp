/* SCRNMAP_InitScissorStructure__Fv -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the bounding box of the map screen element and fills the scissor
 * table with its edges and centre, offset by the global adjust value.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0C5250.c.
 */

extern void HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int id, int *box, float scale);

extern int D_L01_003A8EE8[10];
extern int D_L01_00263078;

void SCRNMAP_InitScissorStructure__Fv(void)
{
    int rect[4];
    int cx;
    int cy;
    int left;
    int right;

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x19E, rect, 0.0f);
    cx = (rect[2] - rect[0]) / 2 + rect[0];
    cy = (rect[3] - rect[1]) / 2 + rect[1];
    right = rect[2] - cx;
    left = cx - rect[0];
    left += 0x100;
    right += 0x100;
    D_L01_003A8EE8[0] = rect[1];
    D_L01_003A8EE8[7] = 0xD2;
    D_L01_003A8EE8[5] = cy;
    D_L01_003A8EE8[6] = left - D_L01_00263078;
    D_L01_003A8EE8[8] = right - D_L01_00263078;
    D_L01_003A8EE8[1] = rect[0];
    D_L01_003A8EE8[2] = rect[2];
    D_L01_003A8EE8[3] = rect[3];
    D_L01_003A8EE8[4] = cx;
    D_L01_003A8EE8[9] = 0xD2;
}
