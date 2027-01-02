/* CHEAT_UpdateDallasChalice__Fv -- 212 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Follows the button sequence of the chalice cheat and restores the player's
 * health the first time it is completed.
 */

typedef struct PLAYER {
    char pad_000[0x274];
    float health;               /* 0x274 */
    float maxHealth;            /* 0x278 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern unsigned int D_L01_00293E70[];
extern unsigned char D_L01_00253EA4;
extern unsigned int D_L01_00253EA8;
extern unsigned char GLOBAL_GetFlag__FUiUc(unsigned int index, unsigned char mask);
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int pad);
extern char *GetStr__Fi(int id);
extern void HUD_ShowOneLiner__FPCcbi(const char *s, int b, int t);

void CHEAT_UpdateDallasChalice__Fv(void)
{
    unsigned int pressed;

    if (GLOBAL_GetFlag__FUiUc(0xCB, 0xFF) && !GLOBAL_GetFlag__FUiUc(0x4A, 0xFF)) {
        pressed = CONTROLLER_GetButtonsPressed__FUi(1);
        if (pressed != 0) {
            if (pressed & ~D_L01_00293E70[D_L01_00253EA8]) {
                D_L01_00253EA8 = 0;
            } else {
                D_L01_00253EA8++;
                if (D_L01_00253EA8 >= 8 && !D_L01_00253EA4) {
                    HUD_ShowOneLiner__FPCcbi(GetStr__Fi(0xA5B), 0, 0x4B);
                    g_pActivePlayer->health = g_pActivePlayer->maxHealth;
                    D_L01_00253EA4 = 1;
                }
            }
        }
    }
}
