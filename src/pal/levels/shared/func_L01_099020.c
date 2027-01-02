/* func_L01_099020 -- 268 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Refreshes the text of an entry of the options menu from the current setting.
 */

typedef struct GlobalVars {
    char pad0[8];
    unsigned int flags;
    char padC[0x1C];
    float invertThird;
    float invertFirst;
    char pad30[4];
    float invertFlight;
    char pad38[0xA];
    unsigned short vibration;
    int subtitles;
} GlobalVars;

extern GlobalVars *pGV;
extern char D_L01_0025DA00[];
extern void PAUSEMENU_SetText__FP10tPAUSEMENUUiUiUib(void *menu, unsigned int row, unsigned int column, unsigned int text, int center);

void func_L01_099020(unsigned int row)
{
    unsigned int text = 0;

    switch (row) {
    case 1:
        text = (pGV->flags & 1) ? 0xA9A : 0xA99;
        break;
    case 2:
        text = pGV->invertFlight < 0.0f ? 0x6E5 : 0x6E4;
        break;
    case 3:
        text = pGV->invertFirst < 0.0f ? 0x6E5 : 0x6E4;
        break;
    case 4:
        text = pGV->invertThird < 0.0f ? 0x6E5 : 0x6E4;
        break;
    case 0:
        text = pGV->vibration ? 0x6F2 : 0x6F3;
        break;
    case 5:
        text = pGV->subtitles ? 0x6DB : 0x6DC;
        break;
    default:
        *(int *)0 = 0;
        break;
    }
    PAUSEMENU_SetText__FP10tPAUSEMENUUiUiUib(D_L01_0025DA00, row, 1, text, 0);
}
