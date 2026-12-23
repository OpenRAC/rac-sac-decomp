/* HUD_Init__FP4VEC4 -- 364 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the whole in-game HUD: text limits, prompts, dialogs, help, the map of the
 * current level, every gauge and screen, and the two render callback queues.
 */

typedef struct VEC4 VEC4;
typedef struct tCALLBACKQUEUE_DATA tCALLBACKQUEUE_DATA;

typedef struct GlobalVars {
    char pad_000[0xECC];
    unsigned int level;                     /* 0xECC */
} GlobalVars;

extern GlobalVars *pGV;
extern unsigned char D_L01_00392D88;
extern unsigned char D_L01_00376580;
extern int D_L01_0025C684;
extern unsigned char D_L01_0025C688;
extern tCALLBACKQUEUE_DATA HUD_CallbackQuePreRender[];
extern tCALLBACKQUEUE_DATA HUD_CallbackQuePostRender[];
extern void HUD_InitMaxCharDrop__Fv(void);
extern void HUD_PromptResetAndInit__Fb(int value);
extern void HUDDIAG_ResetAndInit__Fii(int x, int y);
extern void HUDPROMQ_ResetAndInit__Fii(int x, int y);
extern void HUDHELP_Init__Fv(void);
extern int GAMEMAP_InitMap__FUiP4VEC4(unsigned int level, VEC4 *position);
extern int GAMEMAP_ThisLevelHasMaps__FUi(unsigned int level);
extern int GAMEMAP_IsMapValid__Fv(void);
extern void HUDSOUND_Init__Fv(void);
extern void SCRNQUICKSEL_Init_ForGame__Fv(void);
extern void SCRNWRENCH_Init__Fv(void);
extern void SCRNINVENTORY_Init__Fv(void);
extern void HUD_InitAllMainGameHuds__Fv(void);
extern void HUDBOSSBAR_Init__Fv(void);
extern void HUDTIMERBAR_Init__Fv(void);
extern void HUDKILLCOUNTER_Init__Fv(void);
extern void HUDROUNDCOUNTER_Init__Fv(void);
extern void FADEOVERLAY_Init__Fv(void);
extern void FADEOVERLAY_Pause_Init__Fv(void);
extern void HUDDIAG_Init__Fv(void);
extern void HUDPROMQ_Init__Fv(void);
extern void HUDGENHEALTHBAR_InitAll__Fv(void);
extern void HUDTIMER_Init__Fv(void);
extern void HUDSNIPERRANGE_Init__Fv(void);
extern void HUD3DHEALTHBAR_Init__Fv(void);
extern void HUDHOLOMONOCLEBATTERY_Init__Fv(void);
extern void HUDMOOTATOR_Init__Fv(void);
extern void HUDMEMCARD_Init__Fv(void);
extern void CALLBACKQUEUE_Init__FP19tCALLBACKQUEUE_DATA(tCALLBACKQUEUE_DATA *queue);

void HUD_Init__FP4VEC4(VEC4 *position)
{
    HUD_InitMaxCharDrop__Fv();
    D_L01_00376580++;
    D_L01_00392D88++;
    D_L01_0025C684 = 0;
    D_L01_0025C688 = 0;
    HUD_PromptResetAndInit__Fb(0);
    HUDDIAG_ResetAndInit__Fii(240, 136);
    HUDPROMQ_ResetAndInit__Fii(240, 136);
    HUDHELP_Init__Fv();
    GAMEMAP_InitMap__FUiP4VEC4(pGV->level, position);
    if (!GAMEMAP_ThisLevelHasMaps__FUi(pGV->level)) {
        GAMEMAP_IsMapValid__Fv();
    }
    HUDSOUND_Init__Fv();
    SCRNQUICKSEL_Init_ForGame__Fv();
    SCRNWRENCH_Init__Fv();
    SCRNINVENTORY_Init__Fv();
    HUD_InitAllMainGameHuds__Fv();
    HUDBOSSBAR_Init__Fv();
    HUDTIMERBAR_Init__Fv();
    HUDKILLCOUNTER_Init__Fv();
    HUDROUNDCOUNTER_Init__Fv();
    FADEOVERLAY_Init__Fv();
    FADEOVERLAY_Pause_Init__Fv();
    HUDDIAG_Init__Fv();
    HUDPROMQ_Init__Fv();
    HUDGENHEALTHBAR_InitAll__Fv();
    HUDTIMER_Init__Fv();
    HUDSNIPERRANGE_Init__Fv();
    HUD3DHEALTHBAR_Init__Fv();
    HUDHOLOMONOCLEBATTERY_Init__Fv();
    HUDMOOTATOR_Init__Fv();
    HUDMEMCARD_Init__Fv();
    CALLBACKQUEUE_Init__FP19tCALLBACKQUEUE_DATA(HUD_CallbackQuePreRender);
    CALLBACKQUEUE_Init__FP19tCALLBACKQUEUE_DATA(HUD_CallbackQuePostRender);
}
