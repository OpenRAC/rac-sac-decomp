/* func_L01_08F1A0 -- 468 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chooses the size of the help window for its text: the texts of its two borders and the
 * boxes of its frame and its text.
 */

typedef struct HUD_BoundingBox16 {
    short values[8];
} HUD_BoundingBox16;

extern char *D_L01_0025CB88;
extern int D_L01_0025CB8C;
extern int D_L01_0025CB90;
extern int D_L01_0025CB9C;
extern unsigned int D_L01_0025CBBC;
extern HUD_BoundingBox16 D_L01_003A2F00;
extern HUD_BoundingBox16 D_L01_003A2F10;
extern unsigned int HUDHELP_CalculateWindowSize__FPc(char *text);
extern void HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int element, HUD_BoundingBox16 *box, float time);

void func_L01_08F1A0(void)
{
    D_L01_0025CB9C = 0;
    D_L01_0025CBBC = HUDHELP_CalculateWindowSize__FPc(D_L01_0025CB88);
    switch (D_L01_0025CBBC) {
    case 0:
        D_L01_0025CB90 = 887;
        D_L01_0025CB8C = 882;
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(81, &D_L01_003A2F00, 0.0f);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(87, &D_L01_003A2F10, 0.0f);
        break;
    case 1:
        D_L01_0025CB90 = 888;
        D_L01_0025CB8C = 883;
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(82, &D_L01_003A2F00, 0.0f);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(88, &D_L01_003A2F10, 0.0f);
        break;
    case 2:
        D_L01_0025CB90 = 889;
        D_L01_0025CB8C = 884;
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(83, &D_L01_003A2F00, 0.0f);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(89, &D_L01_003A2F10, 0.0f);
        break;
    case 3:
        D_L01_0025CB90 = 890;
        D_L01_0025CB8C = 885;
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(84, &D_L01_003A2F00, 0.0f);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(90, &D_L01_003A2F10, 0.0f);
        break;
    default:
    case 4:
        D_L01_0025CB90 = 891;
        D_L01_0025CB8C = 886;
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(85, &D_L01_003A2F00, 0.0f);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(91, &D_L01_003A2F10, 0.0f);
        break;
    }
}
