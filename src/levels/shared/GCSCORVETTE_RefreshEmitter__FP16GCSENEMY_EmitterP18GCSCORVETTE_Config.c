/* GCSCORVETTE_RefreshEmitter__FP16GCSENEMY_EmitterP18GCSCORVETTE_Config -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes the flee state, the fragment troupes and the jet effects from the
 * corvette config, then caches the flee distance (negative means unlimited).
 */
/* Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_1067D0.c. */
typedef struct { char pad[0x68]; } Elem;
typedef struct { char pad_00[0x8]; float f_08; char pad_0C[0x154 - 0x0C]; float f_154; } Obj;
extern Elem D_L24_003A43F8[];
extern char D_L24_0025AFF0[];
extern char D_L24_00359468[];
extern char D_L24_00359608[];
void GCSCORVETTE_FleeRefreshConfig__FP27GCSCORVETTE_FleeStateConfig(char *p);
extern void GCSFRAG_RefreshTroupe__FP14GCSFRAG_TroupePC14GCSFRAG_Config(void *, void *);
void JET_EffectRefreshConfig__FP16JET_EffectConfig(char *p);
void GCSCORVETTE_RefreshEmitter__FP16GCSENEMY_EmitterP18GCSCORVETTE_Config(int self, Obj *a1)
{
    unsigned i;
    GCSCORVETTE_FleeRefreshConfig__FP27GCSCORVETTE_FleeStateConfig((char *)a1 + 0x18);
    for (i = 0; i < 9; i++)
        GCSFRAG_RefreshTroupe__FP14GCSFRAG_TroupePC14GCSFRAG_Config(&D_L24_003A43F8[i], D_L24_0025AFF0);
    JET_EffectRefreshConfig__FP16JET_EffectConfig(D_L24_00359468);
    JET_EffectRefreshConfig__FP16JET_EffectConfig(D_L24_00359608);
    a1->f_154 = a1->f_08 < 0.0f ? 1e30f : a1->f_08;
}
