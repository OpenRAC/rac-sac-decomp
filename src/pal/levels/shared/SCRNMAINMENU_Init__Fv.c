/* SCRNMAINMENU_Init__Fv -- 76 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Prepares the main menu: sets the text of its last item, enables the items that
 * are always there and the restart item only when a restart function is set.
 */

typedef struct tPAUSEMENU_NODE {
    int textId;                     /* 0x00 */
    char pad_04[0xC8];
    unsigned char active;           /* 0xCC */
    unsigned char unk_CD;           /* 0xCD */
    char pad_CE[2];
    int action;                     /* 0xD0 */
    char pad_D4[0x14];
} tPAUSEMENU_NODE;

extern void (*D_L01_00263054)(void);
/* The last item, and the active flags of two others. */
extern tPAUSEMENU_NODE D_L01_00262EA8;
extern unsigned char D_L01_00262E8C;
extern unsigned char D_L01_00262BD4;
extern void SCRNMAINMENU_SetMenuDataHackery__Fv(void);

void SCRNMAINMENU_Init__Fv(void)
{
    D_L01_00262EA8.textId = 0x6C0;
    D_L01_00262E8C = 1;
    D_L01_00262EA8.active = 1;
    D_L01_00262BD4 = D_L01_00263054 != 0;
    SCRNMAINMENU_SetMenuDataHackery__Fv();
}
