/* HUD_Init__FP4VEC4 -- 364 bytes. LEVEL1.REL 0x08A470 (30 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x86; 2 of 91 words differ.
 * The whole body matches except the second load of the global game-state
 * pointer (used for the map-availability check): the compiled code puts it
 * in the same register as the first load, while retail uses a different
 * temporary, so the following argument load differs too. Mismatch class is
 * register allocation.
 *
 * Initialises the HUD: calls the max-char-drop setup, clears two globals
 * and bumps two byte counters, resets the prompt, diagnostic and
 * prompt-queue state, initialises the map for the current level, then runs
 * the init of every HUD element and registers the pre-render and
 * post-render callback queues.
 *
 * Reopen with a different declared return type for the map-availability and
 * map-validity calls, or a different shape for the conditional (negated
 * test, or testing the result in a separate statement), since the temporary
 * chosen depends on how long the call result stays live; the global reload
 * itself already matches retail.
 */
typedef struct {
    float v[4];
} VEC4;

typedef struct {
    char pad_00[0xECC];
    unsigned int ecc_ECC;
} GVLite;

extern GVLite *pGV;
extern unsigned char D_L01_00392D88;
extern unsigned char D_L01_00376580;
extern int D_L01_0025C684;
extern unsigned char D_L01_0025C688;
extern char HUD_CallbackQuePreRender[];
extern char HUD_CallbackQuePostRender[];

extern void HUD_InitMaxCharDrop__Fv(void);
extern void HUD_PromptResetAndInit__Fb(int a);
extern void HUDDIAG_ResetAndInit__Fii(int a, int b);
extern void HUDPROMQ_ResetAndInit__Fii(int a, int b);
extern void HUDHELP_Init__Fv(void);
extern void GAMEMAP_InitMap__FUiP4VEC4(unsigned int a, VEC4 *b);
extern int GAMEMAP_ThisLevelHasMaps__FUi(unsigned int a);
extern void GAMEMAP_IsMapValid__Fv(void);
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
extern void CALLBACKQUEUE_Init__FP19tCALLBACKQUEUE_DATA(void *q);

void HUD_Init__FP4VEC4(VEC4 *arg)
{
    HUD_InitMaxCharDrop__Fv();
    D_L01_0025C684 = 0;
    D_L01_00376580 += 1;
    D_L01_00392D88 += 1;
    D_L01_0025C688 = 0;
    HUD_PromptResetAndInit__Fb(0);
    HUDDIAG_ResetAndInit__Fii(0xF0, 0x88);
    HUDPROMQ_ResetAndInit__Fii(0xF0, 0x88);
    HUDHELP_Init__Fv();
    GAMEMAP_InitMap__FUiP4VEC4(pGV->ecc_ECC, arg);
    if (GAMEMAP_ThisLevelHasMaps__FUi(pGV->ecc_ECC) == 0) {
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
