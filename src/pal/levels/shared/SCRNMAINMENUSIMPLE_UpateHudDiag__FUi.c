/* SCRNMAINMENUSIMPLE_UpateHudDiag__FUi -- 168 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Answers the dialog of the simple main menu: on yes restarts or leaves the level,
 * on yes or no closes the dialog, and keeps it open while there is no answer.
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

typedef struct tPAUSEMENU {
    tPAUSEMENU_NODE **items;        /* 0x00 */
    char pad_04[4];
    int selection;                  /* 0x08 */
    char pad_0C[0x10];
    int cursorColor;                /* 0x1C */
} tPAUSEMENU;

extern tPAUSEMENU D_L01_0025E840;
extern int HUDDIAG_GetLastInput__Fv(void);
extern void GCS_RestartLevel__Fv(void);
extern int GCS_CancelLevel__Fv(void);
extern void HUDDIAG_Terminate__Fb(int flag);
extern void HUDDIAG_ShowFor__FUi(unsigned int frames);

void SCRNMAINMENUSIMPLE_UpateHudDiag__FUi(unsigned int buttons)
{
    switch (HUDDIAG_GetLastInput__Fv()) {
    case 2:
        HUDDIAG_Terminate__Fb(0);
        break;
    case 1:
        switch (D_L01_0025E840.items[D_L01_0025E840.selection]->action) {
        case 0x2B:
            GCS_RestartLevel__Fv();
            break;
        case 0x2C:
            GCS_CancelLevel__Fv();
            break;
        }
        HUDDIAG_Terminate__Fb(0);
        break;
    default:
        HUDDIAG_ShowFor__FUi(1);
        break;
    }
}
