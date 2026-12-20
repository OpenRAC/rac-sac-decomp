/* GCSMINI_RefreshEmitter__FP16GCSENEMY_EmitterP14GCSMINI_Config -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes the mini-enemy's evade, launch and flee sub-configs, walks the
 * troupe table refreshing each entry, then refreshes the shared effect config.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_1119C0.c.
 */

struct GCSENEMY_Emitter;
struct GCSMINI_Config;

extern void GCSMINI_EvadeRefreshConfig__FP24GCSMINI_EvadeStateConfig(char *p);
extern void GCSMINI_LaunchRefreshConfig__FP25GCSMINI_LaunchStateConfig(char *p);
extern void GCSMINI_FleeRefreshConfig__FP23GCSMINI_FleeStateConfig(char *p);
extern void GCSFRAG_RefreshTroupe__FP14GCSFRAG_TroupePC14GCSFRAG_Config(char *p, char *cfg);
extern void JET_EffectRefreshConfig__FP16JET_EffectConfig(char *p);
extern char D_L24_003A4FDC[];
extern char D_L24_0025C0A8[];
extern char D_L24_0035C298[];

void GCSMINI_RefreshEmitter__FP16GCSENEMY_EmitterP14GCSMINI_Config(struct GCSENEMY_Emitter *emitter,
    struct GCSMINI_Config *config)
{
    char *s;
    char *g;
    char *p;
    char *end;
    char *base;
    int count;

    s = (char *)config;
    GCSMINI_EvadeRefreshConfig__FP24GCSMINI_EvadeStateConfig(s + 0x7C);
    GCSMINI_LaunchRefreshConfig__FP25GCSMINI_LaunchStateConfig(s + 0x18);
    GCSMINI_FleeRefreshConfig__FP23GCSMINI_FleeStateConfig(s + 0x50);

    g = D_L24_003A4FDC;
    count = *(int *)(g + 0x1C);
    p = (char *)*(int *)(g + 0x18);
    end = p + count * 0x68;
    base = D_L24_0025C0A8;
    while (p != end) {
        GCSFRAG_RefreshTroupe__FP14GCSFRAG_TroupePC14GCSFRAG_Config(p, base);
        p += 0x68;
    }
    JET_EffectRefreshConfig__FP16JET_EffectConfig(D_L24_0035C298);
}
