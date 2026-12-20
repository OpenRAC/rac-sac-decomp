/* func_L01_0A37D0 -- 584 bytes. LEVEL1.REL 0x0A37D0 (30 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x130; 2 of 146 words differ.
 * Everything matches except the order in which the table address and the
 * string buffer address are formed just before the loop; the attempt forms
 * the table address first, the reverse of retail. Mismatch class:
 * instruction scheduling of address setup.
 *
 * Counts the set flag bits in a range of the global variables, stores the
 * total, then builds an eleven-entry pause menu list (name, requirement
 * text and formatted number per entry) and marks the menu ready.
 *
 * Reopen with the string buffer and the table accessed through a single
 * combined structure or with the loop header rewritten so the buffer
 * pointer is the first induction variable the compiler sees, since indexing
 * and pointer-increment variants were already tried.
 */
typedef struct tPAUSEMENU {
    char pad_00[0x14];
    unsigned int flags_14;
} tPAUSEMENU;

typedef struct GlobalVars {
    char pad_00[0x4E0];
    unsigned char flags[1];
} GlobalVars;

typedef struct Ent {
    int id;
    int req;
    int w_08;
    int w_0C;
} Ent;

typedef struct Box {
    short f_00;
    char pad_02[2];
    unsigned short f_04;
    char pad_06[2];
    unsigned short f_08;
    char pad_0A[2];
    unsigned short f_0C;
    char pad_0E[2];
} Box;

extern void *memset(void *dst, int value, unsigned int size);
extern int sprintf(char *buf, const char *fmt, ...);

extern GlobalVars *pGV;
extern int g_skillPointsCompleted;
extern unsigned char *D_L01_00263DE8;
extern tPAUSEMENU D_L01_003A9500;
extern char D_L01_003A95A8[];
extern Ent D_L01_002A1350[];
extern char D_L01_0029FB70[];

extern int PAUSEMENU_BeginAddingMenuItems__FP10tPAUSEMENUPUcUiUi(tPAUSEMENU *m, unsigned char *p, unsigned int a, unsigned int b);
extern void HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int id, Box *box, float scale);
extern int PAUSEMENU_SetScreenLimits__FP10tPAUSEMENUssss(tPAUSEMENU *m, short a, short b, short c, short d);
extern int PAUSEMENU_SetCurrentBoxes__FP10tPAUSEMENUUiUi(tPAUSEMENU *m, unsigned int a, unsigned int b);
extern int PAUSEMENU_SetScrollingItemSeparatorColors__FP10tPAUSEMENUUiUi(tPAUSEMENU *m, unsigned int a, unsigned int b);
extern int PAUSEMENU_SetCurrentActiveAndShowStatus__FP10tPAUSEMENUbT1(tPAUSEMENU *m, int a, int b);
extern unsigned int GetUsrData__Fi(int id);
extern int PAUSEMENU_BeginAddItem__FP10tPAUSEMENUUiUiUiUi(tPAUSEMENU *m, unsigned int a, unsigned int b, unsigned int c, unsigned int d);
extern int PAUSEMENU_AddSubNode__FP10tPAUSEMENUUibUiUiUi23ePAUSEMENU_TEXT_JUSTIFYUi(tPAUSEMENU *m, unsigned int a, int b, unsigned int c, unsigned int d, unsigned int e, int f, unsigned int g);
extern int PAUSEMENU_EndAddItem__FP10tPAUSEMENU(tPAUSEMENU *m);
extern int PAUSEMENU_EndAddingMenuItems__FP10tPAUSEMENU(tPAUSEMENU *m);
extern void func_L01_0A3A18(void);

void func_L01_0A37D0(void)
{
    Box box;
    int cnt;
    unsigned int i;
    unsigned int k;
    unsigned int n;
    unsigned char bit;
    unsigned char *flags;

    cnt = 0;
    memset(D_L01_003A95A8, 0, 0x2C);
    flags = pGV->flags;
    i = 0x18;
    do {
        bit = 1;
        n = i + 1;
        do {
            if (flags[i] & bit) {
                cnt++;
            }
            bit <<= 1;
        } while (bit != 0);
        i = n;
    } while (i < 0x22);
    g_skillPointsCompleted = cnt;
    PAUSEMENU_BeginAddingMenuItems__FP10tPAUSEMENUPUcUiUi(&D_L01_003A9500, D_L01_00263DE8, 0x2031C, 0);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xA7, &box, 0.0f);
    PAUSEMENU_SetScreenLimits__FP10tPAUSEMENUssss(&D_L01_003A9500, box.f_00, box.f_04, box.f_08, box.f_0C);
    PAUSEMENU_SetCurrentBoxes__FP10tPAUSEMENUUiUi(&D_L01_003A9500, 0xA9, 0xFFFFFFFF);
    PAUSEMENU_SetScrollingItemSeparatorColors__FP10tPAUSEMENUUiUi(&D_L01_003A9500, 0x40602020, 0xFFB07050);
    for (k = 0; k < 11; k++) {
        PAUSEMENU_SetCurrentActiveAndShowStatus__FP10tPAUSEMENUbT1(&D_L01_003A9500, 1, 1);
        PAUSEMENU_BeginAddItem__FP10tPAUSEMENUUiUiUiUi(&D_L01_003A9500, GetUsrData__Fi(D_L01_002A1350[k].id + 0x10), 0, 0, 0);
        PAUSEMENU_AddSubNode__FP10tPAUSEMENUUibUiUiUi23ePAUSEMENU_TEXT_JUSTIFYUi(&D_L01_003A9500, cnt < D_L01_002A1350[k].req ? 0x346 : D_L01_002A1350[k].id, 0, 0, 0xA9, 0xFFFFFFFF, 0, 0xFFFFFFFF);
        sprintf(D_L01_003A95A8 + k * 4, D_L01_0029FB70, D_L01_002A1350[k].req);
        PAUSEMENU_AddSubNode__FP10tPAUSEMENUUibUiUiUi23ePAUSEMENU_TEXT_JUSTIFYUi(&D_L01_003A9500, (unsigned int)(D_L01_003A95A8 + k * 4), 1, 0, 0xA8, 0xFFFFFFFF, 2, 0xFFFFFFFF);
        PAUSEMENU_EndAddItem__FP10tPAUSEMENU(&D_L01_003A9500);
    }
    D_L01_003A9500.flags_14 |= 0x14;
    PAUSEMENU_EndAddingMenuItems__FP10tPAUSEMENU(&D_L01_003A9500);
    func_L01_0A3A18();
}
