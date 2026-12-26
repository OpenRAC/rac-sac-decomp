/* HoloMonocle_DefaultHUD__FPv -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the empty frame of the holo-monocle, resets the text boxes and draws
 * the other elements of the view. The result of the texture draw call is not used.
 */

typedef struct AglTexture AglTexture;

typedef struct MonocleState {
    char pad_00[0xA0];
    int field_A0;                   /* 0xA0 */
} MonocleState;

typedef struct Moby {
    char pad_00[0x58];
    MonocleState *state;            /* 0x58 */
} Moby;

typedef struct tFontPrintWindowData {
    char pad_00[0x58];
} tFontPrintWindowData;

extern tFontPrintWindowData D_L01_003B1DB8;
extern tFontPrintWindowData D_L01_003B1E10;

extern AglTexture *GetTextureIDUseTxtName__14DrawObjManagerUi(unsigned int hash);
struct DrawObj;
extern struct DrawObj *HUD_DrawTextureSimpleArea__FP10AglTexturessssUi(AglTexture *texture, short left, short top, short right, short bottom, unsigned int color);
extern void HoloMonocle_ResetDetailTextBox__FP4Mobyb(Moby *moby, int hide);
extern void HUD_FontPrintWindowInitAutoScroll__FP20tFontPrintWindowData(tFontPrintWindowData *window);
extern void HoloMonocle_ExtraHUDElements__FP4Moby(Moby *moby);

void HoloMonocle_DefaultHUD__FPv(Moby *moby)
{
    MonocleState *state = moby->state;

    HUD_DrawTextureSimpleArea__FP10AglTexturessssUi(GetTextureIDUseTxtName__14DrawObjManagerUi(0x98165F4E), 180, 76, 300, 196, 0x22444444);
    HoloMonocle_ResetDetailTextBox__FP4Mobyb(moby, 1);
    state->field_A0 = 0;
    HUD_FontPrintWindowInitAutoScroll__FP20tFontPrintWindowData(&D_L01_003B1DB8);
    HUD_FontPrintWindowInitAutoScroll__FP20tFontPrintWindowData(&D_L01_003B1E10);
    HoloMonocle_ExtraHUDElements__FP4Moby(moby);
}
