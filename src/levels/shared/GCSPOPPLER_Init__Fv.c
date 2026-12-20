/* GCSPOPPLER_Init__Fv -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the popper effect, creates its troupe, initialises the
 * static troupe data from the global GCS record and resets the popper.
 */

extern void JET_EffectRegister__FP16JET_EffectConfig(char *config);
extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(char *troupe, char *type);
extern void GCSENEMY_StaticInitTroupe__FP25GCSENEMY_StaticTroupeDataPC8MobyFormPC14GCSFRAG_Config(char *data, char *form, char *config);
extern void GCSPOPPLER_Reset__Fv(void);
extern char D_L24_0035C438[];
extern char D_L24_003A5000[];
extern char D_L24_0025C1C0[];
extern char D_L24_0025C150[];
extern int g_gcs;

void GCSPOPPLER_Init__Fv(void)
{
    char *troupe;

    JET_EffectRegister__FP16JET_EffectConfig(D_L24_0035C438);
    troupe = D_L24_003A5000;
    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(troupe, D_L24_0025C1C0);
    GCSENEMY_StaticInitTroupe__FP25GCSENEMY_StaticTroupeDataPC8MobyFormPC14GCSFRAG_Config(troupe + 0x1C, (char *)(g_gcs + 0x444), D_L24_0025C150);
    GCSPOPPLER_Reset__Fv();
}
