/* GCSLETTER_Init__Fv -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the letter troupe, initialises its static enemy data from the
 * global game record, and resets the letter state.
 */

extern char D_L24_003A4830[];
extern char D_L24_0025B838[];
extern char D_L24_0025B7D8[];
extern char *g_gcs;

extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(char *troupe, const char *type);
extern void GCSENEMY_StaticInitTroupe__FP25GCSENEMY_StaticTroupeDataPC8MobyFormPC14GCSFRAG_Config(char *data, char *mobyform, const char *config);
extern void GCSLETTER_Reset__Fv(void);

void GCSLETTER_Init__Fv(void)
{
    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(D_L24_003A4830, D_L24_0025B838);
    GCSENEMY_StaticInitTroupe__FP25GCSENEMY_StaticTroupeDataPC8MobyFormPC14GCSFRAG_Config(D_L24_003A4830 + 0x1C, g_gcs + 0x548, D_L24_0025B7D8);
    GCSLETTER_Reset__Fv();
}
