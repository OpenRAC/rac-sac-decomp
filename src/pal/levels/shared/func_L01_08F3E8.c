/* func_L01_08F3E8 -- 608 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Shows a help text: records that it was shown, plays its voice line, and opens the help
 * window for the given time, or for a time that follows from the length of the text.
 */

typedef struct GlobalVars {
    char pad_000[0xC];
    int helpTextEnabled;            /* 0x00C */
    int helpVoiceEnabled;           /* 0x010 */
    char pad_014[0x900 - 0x14];
    unsigned short helpShown[0x2F0]; /* 0x900, help ids are negative */
    int helpShownCount;             /* 0xEE0 */
} GlobalVars;

typedef struct HelpWindow {
    char pad_00[0x20];
    int flags;                      /* 0x20 */
} HelpWindow;

typedef struct HelpFade {
    int state;                      /* 0x00 */
    float target;                   /* 0x04 */
    float duration;                 /* 0x08 */
    unsigned char done;             /* 0x0C */
} HelpFade;

extern struct {
    GlobalVars *p;
} pGV;
extern float G_levelMusicDefaultDuckVolume;
extern int D_L01_0025CB78;
extern int D_L01_0025CB7C;
extern int D_L01_0025CB84;
extern char *D_L01_0025CB88;
extern unsigned char D_L01_0025CB94;
extern unsigned char D_L01_0025CB95;
extern int D_L01_0025CB98;
extern HelpWindow D_L01_003A2EA8;
extern HelpFade D_L01_003A2F30;

extern int HUDHELP_WasHelpForgotten__Fi(int help);
extern void LevelMusic_PlayVO__FPCcf(const char *name, float duckVolume);
extern char *GetHelpStr__Fi(int help);
extern unsigned int strlen(const char *s);
extern unsigned int fptoui(float x);
extern void func_L01_08F1A0(void);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);

static __inline__ unsigned short *At(unsigned short *list, int index)
{
    return &list[index];
}

static __inline__ void StartFade(HelpFade *fade, float target, float duration)
{
    fade->duration = duration;
    fade->state = 0;
    fade->target = target;
    fade->done = 0;
}

void func_L01_08F3E8(const char *voice, int help, unsigned int time, int silent, int force)
{
    if (HUDHELP_WasHelpForgotten__Fi(help)) {
        *At(pGV.p->helpShown, -help) &= ~0x4000;
    } else {
        int index = -help;

        pGV.p->helpShown[index] = ++pGV.p->helpShownCount;
        if (silent)
            *At(pGV.p->helpShown, index) &= ~0x8000;
        else
            *At(pGV.p->helpShown, index) |= 0x8000;
    }
    if (voice != 0 && (!silent || pGV.p->helpVoiceEnabled))
        LevelMusic_PlayVO__FPCcf(voice, silent ? G_levelMusicDefaultDuckVolume : 0.65f);
    if (force || silent || pGV.p->helpTextEnabled) {
        D_L01_0025CB88 = GetHelpStr__Fi(help);
        if (time == 0xFFFFFFFF) {
            unsigned int length = strlen(D_L01_0025CB88);

            D_L01_0025CB84 = fptoui(length / 5 * 30 * 0.016667f * 25.0f);
        } else
            D_L01_0025CB84 = time;
        D_L01_0025CB98 = help;
        D_L01_003A2EA8.flags |= 3;
        D_L01_0025CB94 = 1;
        D_L01_0025CB95 = 1;
        D_L01_0025CB7C = D_L01_0025CB78;
        func_L01_08F1A0();
        StartFade(&D_L01_003A2F30, 1.0f, 0.1f);
        if (D_L01_0025CB94) {
            D_L01_0025CB94 = 0;
            HUDSOUND_Play__F9eHUDSOUND(3);
        }
    }
}
