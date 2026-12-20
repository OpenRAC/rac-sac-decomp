/* GCSMEGAROCK_RefreshEmitter__FP16GCSENEMY_EmitterP18GCSMEGAROCK_Config -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes the megarock enemy's flee, patrol, motor and knock configs, then
 * the fragment troupe and the jet effect config.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_10E858.c.
 */

extern void GCSMEGAROCK_FleeOffscreenRefreshConfig__FP36GCSMEGAROCK_FleeOffscreenStateConfig(char *);
extern void GCSMEGAROCK_FleeToPointRefreshConfig__FP34GCSMEGAROCK_FleeToPointStateConfig(char *);
extern void GCSMEGAROCK_PatrolRefreshConfig__FP29GCSMEGAROCK_PatrolStateConfig(char *);
extern void GCSENEMY_RecoilMotorRefreshConfig__FP26GCSENEMY_RecoilMotorConfig(char *);
extern void GCSENEMY_KnockMotorRefreshConfig__FP25GCSENEMY_KnockMotorConfig(char *);
extern void GCSFRAG_RefreshTroupe__FP14GCSFRAG_TroupePC14GCSFRAG_Config(char *, char *);
extern void JET_EffectRefreshConfig__FP16JET_EffectConfig(char *);
extern char D_L24_0025BC40[];
extern char D_L24_002245D8[];
extern char D_L24_003A4ABC[];
extern char D_L24_0035B7B8[];

void GCSMEGAROCK_RefreshEmitter__FP16GCSENEMY_EmitterP18GCSMEGAROCK_Config(char *emitter, char *cfg)
{
    char *p;
    char *end;

    GCSMEGAROCK_FleeOffscreenRefreshConfig__FP36GCSMEGAROCK_FleeOffscreenStateConfig(cfg + 0x1C);
    GCSMEGAROCK_FleeToPointRefreshConfig__FP34GCSMEGAROCK_FleeToPointStateConfig(cfg + 0x3C);
    GCSMEGAROCK_PatrolRefreshConfig__FP29GCSMEGAROCK_PatrolStateConfig(cfg + 0x58);
    GCSENEMY_RecoilMotorRefreshConfig__FP26GCSENEMY_RecoilMotorConfig(cfg + 0x1B0);
    GCSENEMY_KnockMotorRefreshConfig__FP25GCSENEMY_KnockMotorConfig(D_L24_002245D8);
    p = D_L24_003A4ABC;
    end = p + 0x4E0;
    do {
        GCSFRAG_RefreshTroupe__FP14GCSFRAG_TroupePC14GCSFRAG_Config(p, D_L24_0025BC40);
        p += 0x68;
    } while (p < end);
    JET_EffectRefreshConfig__FP16JET_EffectConfig(D_L24_0035B7B8);
}
