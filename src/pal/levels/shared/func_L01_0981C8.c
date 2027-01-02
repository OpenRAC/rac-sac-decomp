/* func_L01_0981C8 -- 636 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Opens the menu screen that was asked for. The European release has one screen more, 23,
 * where the language is chosen.
 */

typedef struct VEC4 { float x, y, z, w; } VEC4;
extern unsigned int D_L01_00329F0C;
extern float D_L01_0025CEA4;
extern float D_L01_0025CEA8;
extern VEC4 D_L01_003A3140;
extern void SCRNMAP_SetMarkerPositions__Fff(float x, float z);
extern void SCRNMAP_SetPlayerDirVector__FP4VEC4(VEC4 *direction);
extern void SCRNMAINMENU_Init__Fv(void);
extern void SCRNOLDSAV_Init__Fv(void);
extern void SCRNMAP_Init__Fv(void);
extern void SCRNINVENTORY_Enter__Fv(void);
extern void SCRNOPTIONS_Init__Fv(void);
extern void SCRNQUICKSEL_Init__Fv(void);
extern void SCRNAUDIOVIS_Init__Fv(void);
extern void SCRNCAMCTR_Init__Fv(void);
extern void SCRNVENDOR_Init__Fv(void);
extern void SCRNHELPCONTROLS_Init__Fv(void);
extern void SCRNHELPMENU_Init__Fv(void);
extern void SCRNHELPLOG_Init__Fv(void);
extern void SCRNPROMPTQ_Init__Fv(void);
extern void SCRNLOADING_Init__Fv(void);
extern void SCRN_NOSCREEN_Init__Fv(void);
extern void SCRNPAUSEDPROMPT_Init__Fv(void);
extern void SCRNMP_IGSAVE_Init__Fv(void);
extern void SCRNHELPMOVES_Init__Fv(void);
extern void SCRNSPECIALMENU_Init__Fv(void);
extern void SCRNGAMECHEATS_Init__Fv(void);
extern void SCRNSKINSCREEN_Init__Fv(void);
extern void SCRNSKILLPOINTS_Init__Fv(void);
extern void SCRNCINEMATICS_Init__Fv(void);
extern void SCRNMODVENDOR_Init__Fv(void);
extern void SCRNMISSIONS_Init__Fv(void);
extern void SCRNCHEATS_Init__Fv(void);
extern void SCRN_CHOOSELANG_Init__Fv(void);
extern void SCRNGALACTICMAP_Init__Fv(void);
extern void SCRNCHALLMENU_Init__Fv(void);
extern void SCRNMAINMENUSIMPLE_Init__Fv(void);
extern void SCRNRATCHETARENA_Init__Fv(void);
extern void SCRNGADGETBOTARENA_Init__Fv(void);
extern void SCRNWRENCH_Enter__Fv(void);
extern void SCRNVEHICLECHALLENGES_Init__Fv(void);

void func_L01_0981C8(void)
{
    switch (D_L01_00329F0C) {
    case 3:
        SCRNMAINMENU_Init__Fv();
        break;
    case 42:
        SCRNOLDSAV_Init__Fv();
        break;
    case 2:
        SCRNMAP_SetMarkerPositions__Fff(D_L01_0025CEA4, D_L01_0025CEA8);
        SCRNMAP_SetPlayerDirVector__FP4VEC4(&D_L01_003A3140);
        SCRNMAP_Init__Fv();
        break;
    case 4:
        SCRNINVENTORY_Enter__Fv();
        break;
    case 5:
        SCRNOPTIONS_Init__Fv();
        break;
    case 1:
        SCRNQUICKSEL_Init__Fv();
        break;
    case 6:
        SCRNAUDIOVIS_Init__Fv();
        break;
    case 7:
        SCRNCAMCTR_Init__Fv();
        break;
    case 8:
    case 16:
        SCRNVENDOR_Init__Fv();
        break;
    case 11:
        SCRNHELPCONTROLS_Init__Fv();
        break;
    case 24:
        SCRNHELPMENU_Init__Fv();
        break;
    case 25:
        SCRNHELPLOG_Init__Fv();
        break;
    case 32:
        SCRNPROMPTQ_Init__Fv();
        break;
    case 33:
        SCRNLOADING_Init__Fv();
        break;
    case 40:
        SCRN_NOSCREEN_Init__Fv();
        break;
    case 34:
        SCRNPAUSEDPROMPT_Init__Fv();
        break;
    case 41:
        SCRNMP_IGSAVE_Init__Fv();
        break;
    case 26:
        SCRNHELPMOVES_Init__Fv();
        break;
    case 27:
        SCRNSPECIALMENU_Init__Fv();
        break;
    case 28:
        SCRNGAMECHEATS_Init__Fv();
        break;
    case 29:
        SCRNSKINSCREEN_Init__Fv();
        break;
    case 30:
        SCRNSKILLPOINTS_Init__Fv();
        break;
    case 31:
        SCRNCINEMATICS_Init__Fv();
        break;
    case 12:
        SCRNMODVENDOR_Init__Fv();
        break;
    case 13:
        SCRNMISSIONS_Init__Fv();
        break;
    case 17:
        SCRNCHEATS_Init__Fv();
        break;
    case 23:
        SCRN_CHOOSELANG_Init__Fv();
        break;
    case 14:
        SCRNGALACTICMAP_Init__Fv();
        break;
    case 15:
        SCRNCHALLMENU_Init__Fv();
        break;
    case 39:
        SCRNMAINMENUSIMPLE_Init__Fv();
        break;
    case 35:
        SCRNRATCHETARENA_Init__Fv();
        break;
    case 36:
        SCRNGADGETBOTARENA_Init__Fv();
        break;
    case 37:
        SCRNWRENCH_Enter__Fv();
        break;
    case 38:
        SCRNVEHICLECHALLENGES_Init__Fv();
        break;
    }
}
