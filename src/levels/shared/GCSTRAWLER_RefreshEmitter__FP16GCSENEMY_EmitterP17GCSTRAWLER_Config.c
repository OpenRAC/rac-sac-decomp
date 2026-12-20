/* GCSTRAWLER_RefreshEmitter__FP16GCSENEMY_EmitterP17GCSTRAWLER_Config -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes the strawler's flee, recoil and knock sub-configs, then
 * refreshes the fragment troupe pool and the jet effect config.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_10E858.c.
 */

extern char D_L24_0025C250[];
extern char D_L24_003A5084[];
extern char D_L24_00224D48[];
extern char D_L24_0035C5D8[];

void GCSTRAWLER_FleeOffscreenRefreshConfig__FP35GCSTRAWLER_FleeOffscreenStateConfig(char *p);
void GCSTRAWLER_FleeToPointRefreshConfig__FP33GCSTRAWLER_FleeToPointStateConfig(char *p);
void GCSENEMY_RecoilMotorRefreshConfig__FP26GCSENEMY_RecoilMotorConfig(char *p);
void GCSENEMY_KnockMotorRefreshConfig__FP25GCSENEMY_KnockMotorConfig(char *p);
void GCSFRAG_RefreshTroupe__FP14GCSFRAG_TroupePC14GCSFRAG_Config(char *troupe, char *cfg);
void JET_EffectRefreshConfig__FP16JET_EffectConfig(char *p);

void GCSTRAWLER_RefreshEmitter__FP16GCSENEMY_EmitterP17GCSTRAWLER_Config(char *emitter, char *cfg)
{
    char *t;
    char *end;

    GCSTRAWLER_FleeOffscreenRefreshConfig__FP35GCSTRAWLER_FleeOffscreenStateConfig(cfg + 0x18);
    GCSTRAWLER_FleeToPointRefreshConfig__FP33GCSTRAWLER_FleeToPointStateConfig(cfg + 0x38);
    GCSENEMY_RecoilMotorRefreshConfig__FP26GCSENEMY_RecoilMotorConfig(cfg + 0x118);
    GCSENEMY_KnockMotorRefreshConfig__FP25GCSENEMY_KnockMotorConfig(D_L24_00224D48);

    t = D_L24_003A5084;
    end = t + 0x340;
    do {
        GCSFRAG_RefreshTroupe__FP14GCSFRAG_TroupePC14GCSFRAG_Config(t, D_L24_0025C250);
        t += 0x68;
    } while (t < end);

    JET_EffectRefreshConfig__FP16JET_EffectConfig(D_L24_0035C5D8);
}
