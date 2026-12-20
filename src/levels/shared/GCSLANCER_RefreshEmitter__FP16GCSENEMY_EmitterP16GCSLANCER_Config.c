/* GCSLANCER_RefreshEmitter__FP16GCSENEMY_EmitterP16GCSLANCER_Config -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes the lancer's emitter configuration: its state configs, the
 * troupe table, the effect, shield and laser configs, then recomputes the
 * inverse of the config's scale factor.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_10ABD8.c.
 */
typedef struct {
    char pad_00[0x8];
    float f8;
    char pad_0C[0x100];
    float f10C;
} Cfg;

typedef struct {
    char pad_00[0x18];
    char *first_18;
    int count_1C;
} Table;

extern Table D_L24_003A47DC;
extern char D_L24_0025B6F0[];
extern char D_L24_0035AA28[];
extern char D_L24_0035AE08[];
extern char D_L24_0035ABC8[];
extern char g_gcslancer_shield_type[];
extern char g_gcslancer_laser_type[];

extern void GCSLANCER_StrafeRefreshConfig__FP27GCSLANCER_StrafeStateConfig(char *cfg);
extern void GCSLANCER_FleeRefreshConfig__FP25GCSLANCER_FleeStateConfig(char *cfg);
extern void GCSFRAG_RefreshTroupe__FP14GCSFRAG_TroupePC14GCSFRAG_Config(char *troupe, char *cfg);
extern void JET_EffectRefreshConfig__FP16JET_EffectConfig(char *cfg);
extern void GCSSHIELD_RefreshConfig__FP20GCSSHIELD_EffectTypeP22GCSSHIELD_EffectConfig(char *type, char *cfg);
extern void GCSLASER_RefreshConfig__FP15GCSLASER_Config(char *cfg);
extern void GCSLASER_RefreshType__FP13GCSLASER_TypePC15GCSLASER_Config(char *type, char *cfg);

void GCSLANCER_RefreshEmitter__FP16GCSENEMY_EmitterP16GCSLANCER_Config(char *emitter, Cfg *cfg)
{
    char *p;
    char *end;
    char *e;
    char *troupe_cfg;

    GCSLANCER_StrafeRefreshConfig__FP27GCSLANCER_StrafeStateConfig((char *)cfg + 0x34);
    GCSLANCER_FleeRefreshConfig__FP25GCSLANCER_FleeStateConfig((char *)cfg + 0x14);
    troupe_cfg = D_L24_0025B6F0;
    p = D_L24_003A47DC.first_18;
    end = p + D_L24_003A47DC.count_1C * 0x68;
    while (p != end) {
        GCSFRAG_RefreshTroupe__FP14GCSFRAG_TroupePC14GCSFRAG_Config(p, troupe_cfg);
        p += 0x68;
    }
    e = D_L24_0035AE08;
    JET_EffectRefreshConfig__FP16JET_EffectConfig(D_L24_0035AA28);
    GCSSHIELD_RefreshConfig__FP20GCSSHIELD_EffectTypeP22GCSSHIELD_EffectConfig(g_gcslancer_shield_type, D_L24_0035ABC8);
    GCSLASER_RefreshConfig__FP15GCSLASER_Config(e);
    GCSLASER_RefreshType__FP13GCSLASER_TypePC15GCSLASER_Config(g_gcslancer_laser_type, e);
    cfg->f10C = 1.0f / cfg->f8;
}
