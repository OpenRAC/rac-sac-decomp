/* TimedButtonController_DrawIcon__F11InputButtonffUiUi -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the icon of a button on the beat track with the texture and row of that
 * button. The material parameter is not used: the common icon material is taken.
 */

typedef struct ButtonIcon {
    unsigned int texture;                   /* 0x00 */
    int row;                                /* 0x04 */
    unsigned int mask;                      /* 0x08 */
    int unk_0C;                             /* 0x0C */
} ButtonIcon;

extern unsigned int D_L02_00347E08;
extern ButtonIcon D_L02_0024A768[];
extern unsigned int DRAW_SetMaterialLayer__FUi10DRAW_Layer(unsigned int material, int layer);
extern void TimedButtonController_DrawIcon__FffUiUiUii(float beat, float now, unsigned int color, unsigned int material, unsigned int texture, int row);

void TimedButtonController_DrawIcon__F11InputButtonffUiUi(int button, float beat, float now, unsigned int color, unsigned int material)
{
    ButtonIcon *icon = &D_L02_0024A768[button];

    TimedButtonController_DrawIcon__FffUiUiUii(beat, now, color, DRAW_SetMaterialLayer__FUi10DRAW_Layer(D_L02_00347E08, 30), icon->texture, icon->row);
}
