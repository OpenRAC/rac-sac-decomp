/* GCSBOMBER_Init__Fv -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the bomber's effects, creates its actor troupe, initializes the
 * troupe data from the GCS block, and resets the bomber.
 */

typedef struct {
    char pad_00[0x14];
    int w14;                 /* 0x14 */
} GcsBlock;

typedef struct {
    char pad_00[0x3C];
    int w3C;                 /* 0x3C */
} BomberTroupe;

extern char *g_gcs;
extern char D_L24_00358F88[];
extern char D_L24_00359128[];
extern char D_L24_003592C8[];
extern char D_L24_003A4370[];
extern char D_L24_0025AF60[];
extern char D_L24_0025AEB0[];

extern void JET_EffectRegister__FP16JET_EffectConfig(void *cfg);
extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(void *troupe, void *type);
extern void GCSENEMY_StaticInitTroupe__FP25GCSENEMY_StaticTroupeDataPC8MobyFormPC14GCSFRAG_Config(void *d, void *s, void *cfg);
extern void GCSBOMBER_Reset__Fv(void);

void GCSBOMBER_Init__Fv(void)
{
    BomberTroupe *t;
    GcsBlock *b;

    JET_EffectRegister__FP16JET_EffectConfig(D_L24_00358F88);
    JET_EffectRegister__FP16JET_EffectConfig(D_L24_00359128);
    JET_EffectRegister__FP16JET_EffectConfig(D_L24_003592C8);

    t = (BomberTroupe *)D_L24_003A4370;
    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(t, D_L24_0025AF60);
    b = (GcsBlock *)(g_gcs + 0x3DC);
    GCSENEMY_StaticInitTroupe__FP25GCSENEMY_StaticTroupeDataPC8MobyFormPC14GCSFRAG_Config(
        (char *)t + 0x1C, b, D_L24_0025AEB0);
    t->w3C = b->w14;
    GCSBOMBER_Reset__Fv();
}
