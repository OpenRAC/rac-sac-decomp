/* func_L01_097F88 -- 588 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Leaves the menu screen that is open. The European release has one screen more, 23, where
 * the language is chosen.
 */

extern unsigned int D_L01_00329F0C;
extern void SCRNQUICKSEL_Exit__Fv(void);
extern void SCRNOLDSAV_Exit__Fv(void);
extern void SCRNMAP_Exit__Fv(void);
extern void SCRNINVENTORY_Exit__Fv(void);
extern void SCRNOPTIONS_Exit__Fv(void);
extern void SCRNAUDIOVIS_Exit__Fv(void);
extern void SCRNCAMCTR_Exit__Fv(void);
extern void SCRNVENDOR_Exit__Fv(void);
extern void SCRNHELPCONTROLS_Exit__Fv(void);
extern void SCRNHELPMENU_Exit__Fv(void);
extern void SCRNHELPLOG_Exit__Fv(void);
extern void SCRNPROMPTQ_Exit__Fv(void);
extern void SCRNLOADING_Exit__Fv(void);
extern void SCRN_NOSCREEN_Exit__Fv(void);
extern void SCRNPAUSEDPROMPT_Exit__Fv(void);
extern void SCRNMP_IGSAVE_Exit__Fv(void);
extern void SCRNHELPMOVES_Exit__Fv(void);
extern void SCRNSPECIALMENU_Exit__Fv(void);
extern void SCRNGAMECHEATS_Exit__Fv(void);
extern void SCRNSKINSCREEN_Exit__Fv(void);
extern void SCRNSKILLPOINTS_Exit__Fv(void);
extern void SCRNCINEMATICS_Exit__Fv(void);
extern void SCRNMODVENDOR_Exit__Fv(void);
extern void SCRNMISSIONS_Exit__Fv(void);
extern void SCRNCHEATS_Exit__Fv(void);
extern void SCRN_CHOOSELANG_Exit__Fv(void);
extern void SCRNGALACTICMAP_Exit__Fv(void);
extern void SCRNCHALLMENU_Exit__Fv(void);
extern void SCRNMAINMENUSIMPLE_Exit__Fv(void);
extern void SCRNRATCHETARENA_Exit__Fv(void);
extern void SCRNGADGETBOTARENA_Exit__Fv(void);
extern void SCRNWRENCH_Exit__Fv(void);
extern void SCRNVEHICLECHALLENGES_Exit__Fv(void);

void func_L01_097F88(void)
{
    switch (D_L01_00329F0C) {
    case 1:
        SCRNQUICKSEL_Exit__Fv();
        break;
    case 42:
        SCRNOLDSAV_Exit__Fv();
        break;
    case 2:
        SCRNMAP_Exit__Fv();
        break;
    case 4:
        SCRNINVENTORY_Exit__Fv();
        break;
    case 5:
        SCRNOPTIONS_Exit__Fv();
        break;
    case 6:
        SCRNAUDIOVIS_Exit__Fv();
        break;
    case 7:
        SCRNCAMCTR_Exit__Fv();
        break;
    case 8:
    case 16:
        SCRNVENDOR_Exit__Fv();
        break;
    case 11:
        SCRNHELPCONTROLS_Exit__Fv();
        break;
    case 24:
        SCRNHELPMENU_Exit__Fv();
        break;
    case 25:
        SCRNHELPLOG_Exit__Fv();
        break;
    case 32:
        SCRNPROMPTQ_Exit__Fv();
        break;
    case 33:
        SCRNLOADING_Exit__Fv();
        break;
    case 40:
        SCRN_NOSCREEN_Exit__Fv();
        break;
    case 34:
        SCRNPAUSEDPROMPT_Exit__Fv();
        break;
    case 41:
        SCRNMP_IGSAVE_Exit__Fv();
        break;
    case 26:
        SCRNHELPMOVES_Exit__Fv();
        break;
    case 27:
        SCRNSPECIALMENU_Exit__Fv();
        break;
    case 28:
        SCRNGAMECHEATS_Exit__Fv();
        break;
    case 29:
        SCRNSKINSCREEN_Exit__Fv();
        break;
    case 30:
        SCRNSKILLPOINTS_Exit__Fv();
        break;
    case 31:
        SCRNCINEMATICS_Exit__Fv();
        break;
    case 12:
        SCRNMODVENDOR_Exit__Fv();
        break;
    case 13:
        SCRNMISSIONS_Exit__Fv();
        break;
    case 17:
        SCRNCHEATS_Exit__Fv();
        break;
    case 23:
        SCRN_CHOOSELANG_Exit__Fv();
        break;
    case 14:
        SCRNGALACTICMAP_Exit__Fv();
        break;
    case 15:
        SCRNCHALLMENU_Exit__Fv();
        break;
    case 39:
        SCRNMAINMENUSIMPLE_Exit__Fv();
        break;
    case 35:
        SCRNRATCHETARENA_Exit__Fv();
        break;
    case 36:
        SCRNGADGETBOTARENA_Exit__Fv();
        break;
    case 37:
        SCRNWRENCH_Exit__Fv();
        break;
    case 38:
        SCRNVEHICLECHALLENGES_Exit__Fv();
        break;
    }
}
