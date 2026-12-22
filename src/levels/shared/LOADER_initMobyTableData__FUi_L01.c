/* LOADER_initMobyTableData__FUi -- 532 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Assigns the moby update functions of a level.
 */

extern void LEVEL01_MUSEUM_MobyAssign__Fv(void);
extern void LEVEL01_TIMING_MobyAssign__Fv(void);
extern void LEVEL01_PRISON_MobyAssign__Fv(void);
extern void LEVEL02_SKYSCRAPERS_MobyAssign__Fv(void);
extern void LEVEL02_GIANT_MobyAssign__Fv(void);
extern void LEVEL03_COUNTESS_MobyAssign__Fv(void);
extern void LEVEL03_CAFETERIA_MobyAssign__Fv(void);
extern void LEVEL03_SNOWBOARD_MobyAssign__Fv(void);
extern void LEVEL04_CARNIVAL_MobyAssign__Fv(void);
extern void LEVEL04_GONDOLA_MobyAssign__Fv(void);
extern void LEVEL05_CASINO_MobyAssign__Fv(void);
extern void LEVEL05_YARD_MobyAssign__Fv(void);
extern void LEVEL05_HIGHSTAKES_MobyAssign__Fv(void);
extern void LEVEL06_LAB_MobyAssign__Fv(void);
extern void LEVEL06_QWARK_MobyAssign__Fv(void);
extern void LEVEL06_RACE_MobyAssign__Fv(void);
extern void LEVEL07_FOUNDRY_MobyAssign__Fv(void);
extern void LEVEL07_GADGEBOT_MobyAssign__Fv(void);
extern void LEVEL07_SHOWER_MobyAssign__Fv(void);
extern void LEVEL08_SARGASSO_MobyAssign__Fv(void);
extern void LEVEL08_QWARK_MobyAssign__Fv(void);
extern void LEVEL08_GIANTCLANK_MobyAssign__Fv(void);
extern void LEVEL09_ESCAPE_MobyAssign__Fv(void);
extern void LEVEL09_CARCHASE_MobyAssign__Fv(void);
extern void LEVEL09_QWARKDAM_MobyAssign__Fv(void);
extern void LEVEL10_GADGEBOT_MobyAssign__Fv(void);
extern void LEVEL10_BASE_MobyAssign__Fv(void);
extern void LEVEL10_BOSS_MobyAssign__Fv(void);
extern void HIG_TREEHOUSE_MobyAssign__Fv(void);
extern void HIG_CREDITS_MobyAssign__Fv(void);

void LOADER_initMobyTableData__FUi(unsigned int level)
{
    switch (level) {
    case 1:
        LEVEL01_MUSEUM_MobyAssign__Fv();
        break;
    case 2:
        LEVEL01_TIMING_MobyAssign__Fv();
        break;
    case 3:
        LEVEL01_PRISON_MobyAssign__Fv();
        break;
    case 4:
        LEVEL02_SKYSCRAPERS_MobyAssign__Fv();
        break;
    case 5:
        LEVEL02_GIANT_MobyAssign__Fv();
        break;
    case 7:
        LEVEL03_COUNTESS_MobyAssign__Fv();
        break;
    case 9:
        LEVEL03_CAFETERIA_MobyAssign__Fv();
        break;
    case 8:
        LEVEL03_SNOWBOARD_MobyAssign__Fv();
        break;
    case 10:
        LEVEL04_CARNIVAL_MobyAssign__Fv();
        break;
    case 11:
        LEVEL04_GONDOLA_MobyAssign__Fv();
        break;
    case 13:
        LEVEL05_CASINO_MobyAssign__Fv();
        break;
    case 14:
        LEVEL05_YARD_MobyAssign__Fv();
        break;
    case 15:
        LEVEL05_HIGHSTAKES_MobyAssign__Fv();
        break;
    case 16:
        LEVEL06_LAB_MobyAssign__Fv();
        break;
    case 18:
        LEVEL06_QWARK_MobyAssign__Fv();
        break;
    case 17:
        LEVEL06_RACE_MobyAssign__Fv();
        break;
    case 19:
        LEVEL07_FOUNDRY_MobyAssign__Fv();
        break;
    case 20:
        LEVEL07_GADGEBOT_MobyAssign__Fv();
        break;
    case 21:
        LEVEL07_SHOWER_MobyAssign__Fv();
        break;
    case 22:
        LEVEL08_SARGASSO_MobyAssign__Fv();
        break;
    case 23:
        LEVEL08_QWARK_MobyAssign__Fv();
        break;
    case 24:
        LEVEL08_GIANTCLANK_MobyAssign__Fv();
        break;
    case 25:
        LEVEL09_ESCAPE_MobyAssign__Fv();
        break;
    case 26:
        LEVEL09_CARCHASE_MobyAssign__Fv();
        break;
    case 27:
        LEVEL09_QWARKDAM_MobyAssign__Fv();
        break;
    case 28:
        LEVEL10_GADGEBOT_MobyAssign__Fv();
        break;
    case 29:
        LEVEL10_BASE_MobyAssign__Fv();
        break;
    case 30:
        LEVEL10_BOSS_MobyAssign__Fv();
        break;
    case 31:
        HIG_TREEHOUSE_MobyAssign__Fv();
        break;
    case 32:
        HIG_CREDITS_MobyAssign__Fv();
        break;
    }
}
