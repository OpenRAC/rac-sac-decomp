/* SCRNCHALLMENU_Init__Fv -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Opens the challenge menu and fills in its data; the first entry is turned
 * off when the menu is locked.
 */

typedef struct ChallengeMenuData {
    char pad_00[0xCC];
    unsigned char enabled;          /* 0xCC */
} ChallengeMenuData;

extern ChallengeMenuData D_L01_0025E100;
extern unsigned char D_L01_0025E39C;

extern void SCRNCHALLMENU_SetMenuDataHackery__Fv(void);

void SCRNCHALLMENU_Init__Fv(void)
{
    D_L01_0025E100.enabled = 1;
    SCRNCHALLMENU_SetMenuDataHackery__Fv();
    if (D_L01_0025E39C)
        D_L01_0025E100.enabled = 0;
}
