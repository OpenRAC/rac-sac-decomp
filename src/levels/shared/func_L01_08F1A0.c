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

extern char *L_25CB88;
extern int L_25CB8C;
extern int L_25CB90;
extern int L_25CB9C;
extern unsigned int L_25CBBC;
extern HUD_BoundingBox16 L_3A2F00;
extern HUD_BoundingBox16 L_3A2F10;
extern unsigned int HUDHELP_CalculateWindowSize__FPc(char *text);
extern void HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int element, HUD_BoundingBox16 *box, float time);

void func_L01_08F1A0(void)
{
    L_25CB9C = 0;
    L_25CBBC = HUDHELP_CalculateWindowSize__FPc(L_25CB88);
    switch (L_25CBBC) {
    case 0:
        L_25CB90 = 887;
        L_25CB8C = 882;
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(81, &L_3A2F00, 0.0f);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(87, &L_3A2F10, 0.0f);
        break;
    case 1:
        L_25CB90 = 888;
        L_25CB8C = 883;
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(82, &L_3A2F00, 0.0f);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(88, &L_3A2F10, 0.0f);
        break;
    case 2:
        L_25CB90 = 889;
        L_25CB8C = 884;
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(83, &L_3A2F00, 0.0f);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(89, &L_3A2F10, 0.0f);
        break;
    case 3:
        L_25CB90 = 890;
        L_25CB8C = 885;
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(84, &L_3A2F00, 0.0f);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(90, &L_3A2F10, 0.0f);
        break;
    default:
    case 4:
        L_25CB90 = 891;
        L_25CB8C = 886;
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(85, &L_3A2F00, 0.0f);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(91, &L_3A2F10, 0.0f);
        break;
    }
}
