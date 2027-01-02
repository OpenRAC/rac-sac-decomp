/* HUDDIAG_Update__FUi -- 756 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Counts down the time the dialog window still shows and closes it at the end.
 * While it shows, the picture behind it is dimmed and, after a short delay, the
 * pressed buttons become the answer that the type of the dialog allows.
 *
 * The retail code also counts to three in a loop with an empty body, has a case for
 * type 0 that does nothing, and clears the answer a second time for an unknown type.
 */

typedef struct DialogWindow {
    int unk_00;
    int unk_04;
    unsigned int widget;    /* 0x08 */
    int unk_0C[3];
} DialogWindow;

typedef struct tFADEOVERLAY tFADEOVERLAY;

/* frames that the dialog still shows */
extern int D_FE_000FB718;

/* type of the dialog */
extern unsigned int D_FE_000FB71C;

/* frames before input counts */
extern int D_FE_000FB724;

/* answer */
extern int D_FE_000FB734;

/* frames that the dialog stays hidden */
extern int D_FE_000FB738;

/* window in use */
extern int D_FE_000FB73C;

/* the windows of the dialog */
extern DialogWindow D_FE_000FB740[];

extern tFADEOVERLAY D_FE_001B29E0;
extern void HUDDIAG_Terminate__Fb(int silent);

extern void FADEOVERLAYOBJ_Refresh__FP12tFADEOVERLAYUiUcUcUcb(tFADEOVERLAY *overlay, unsigned int color,
                                                             unsigned char fadeIn, unsigned char fadeOut,
                                                             unsigned char hold, int force);

extern int HUD_SetWidgetVisibility__FUib(unsigned int widget, int visible);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);

static __inline__ void ShowWindow(void)
{
    HUD_SetWidgetVisibility__FUib(D_FE_000FB740[D_FE_000FB73C].widget, 1);
}

static __inline__ void Answer(int answer, int sound)
{
    D_FE_000FB734 = answer;
    HUDSOUND_Play__F9eHUDSOUND(sound);
}

void HUDDIAG_Update__FUi(unsigned int pressed)
{
    unsigned int i;

    if (D_FE_000FB738 != 0) {
        D_FE_000FB738--;
        return;
    }
    D_FE_000FB734 = 0;
    if (D_FE_000FB718 == 0)
        return;
    D_FE_000FB718--;
    if (D_FE_000FB718 == 0) {
        HUDDIAG_Terminate__Fb(0);
        return;
    }
    FADEOVERLAYOBJ_Refresh__FP12tFADEOVERLAYUiUcUcUcb(&D_FE_001B29E0, 0xB0000000, 32, 32, 2, 0);
    if (D_FE_000FB724 != 0) {
        D_FE_000FB724--;
        return;
    }
    for (i = 0; i < 3; i++)
        ;
    switch (D_FE_000FB71C) {
    case 0:
        break;
    case 2:
        ShowWindow();
        if (pressed & 0x10) {
            Answer(2, 0);
            HUDSOUND_Play__F9eHUDSOUND(7);
        }
        break;
    case 1:
        ShowWindow();
        if (pressed & 0x80)
            Answer(1, 1);
        break;
    case 3:
        ShowWindow();
        if (pressed & 0x10) {
            HUDSOUND_Play__F9eHUDSOUND(0);
            HUDSOUND_Play__F9eHUDSOUND(7);
            D_FE_000FB734 = 2;
        } else if (pressed & 0x40) {
            HUDSOUND_Play__F9eHUDSOUND(1);
            HUDSOUND_Play__F9eHUDSOUND(7);
            D_FE_000FB734 = 1;
        }
        break;
    case 4:
        ShowWindow();
        if (pressed & 0x20) {
            HUDSOUND_Play__F9eHUDSOUND(0);
            HUDSOUND_Play__F9eHUDSOUND(7);
            D_FE_000FB734 = 3;
        } else if (pressed & 0x40) {
            HUDSOUND_Play__F9eHUDSOUND(1);
            HUDSOUND_Play__F9eHUDSOUND(7);
            D_FE_000FB734 = 4;
        }
        break;
    case 5:
        ShowWindow();
        if (pressed & 0x10) {
            HUDSOUND_Play__F9eHUDSOUND(0);
            HUDSOUND_Play__F9eHUDSOUND(7);
            D_FE_000FB734 = 2;
        } else if (pressed & 0x20) {
            HUDSOUND_Play__F9eHUDSOUND(1);
            HUDSOUND_Play__F9eHUDSOUND(7);
            D_FE_000FB734 = 1;
        }
        break;
    case 6:
        ShowWindow();
        if (pressed & 0x10) {
            HUDSOUND_Play__F9eHUDSOUND(0);
            HUDSOUND_Play__F9eHUDSOUND(7);
            D_FE_000FB734 = 2;
        } else if (pressed & 0x80) {
            HUDSOUND_Play__F9eHUDSOUND(1);
            HUDSOUND_Play__F9eHUDSOUND(7);
            D_FE_000FB734 = 1;
        }
        break;
    default:
        D_FE_000FB734 = 0;
        break;
    }
}
