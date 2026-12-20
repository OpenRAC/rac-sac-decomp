/* GCSMAXI_RefreshEmitter__FP16GCSENEMY_EmitterP14GCSMAXI_Config -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes the maxi enemy's flee, motor and knock configs, then the fragment
 * troupe and the jet effect config.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_10E858.c.
 */

extern void GCSMAXI_FleeOffscreenRefreshConfig__FP32GCSMAXI_FleeOffscreenStateConfig(char *);
extern void GCSMAXI_FleeToPointRefreshConfig__FP30GCSMAXI_FleeToPointStateConfig(char *);
extern void GCSENEMY_RecoilMotorRefreshConfig__FP26GCSENEMY_RecoilMotorConfig(char *);
extern void GCSENEMY_KnockMotorRefreshConfig__FP25GCSENEMY_KnockMotorConfig(char *);
extern void GCSFRAG_RefreshTroupe__FP14GCSFRAG_TroupePC14GCSFRAG_Config(char *, char *);
extern void JET_EffectRefreshConfig__FP16JET_EffectConfig(char *);
extern char D_L24_00224488[];
extern char D_L24_003A48B4[];
extern char D_L24_0025B8A8[];
extern char D_L24_0035AF28[];

void GCSMAXI_RefreshEmitter__FP16GCSENEMY_EmitterP14GCSMAXI_Config(char *emitter, char *cfg)
{
    char *p;
    char *end;

    GCSMAXI_FleeOffscreenRefreshConfig__FP32GCSMAXI_FleeOffscreenStateConfig(cfg + 0x14);
    GCSMAXI_FleeToPointRefreshConfig__FP30GCSMAXI_FleeToPointStateConfig(cfg + 0x34);
    GCSENEMY_RecoilMotorRefreshConfig__FP26GCSENEMY_RecoilMotorConfig(cfg + 0x114);
    GCSENEMY_KnockMotorRefreshConfig__FP25GCSENEMY_KnockMotorConfig(D_L24_00224488);
    p = D_L24_003A48B4;
    end = p + 0x1A0;
    do {
        GCSFRAG_RefreshTroupe__FP14GCSFRAG_TroupePC14GCSFRAG_Config(p, D_L24_0025B8A8);
        p += 0x68;
    } while (p < end);
    JET_EffectRefreshConfig__FP16JET_EffectConfig(D_L24_0035AF28);
}
