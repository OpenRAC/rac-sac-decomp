/* GCSPOPPLER_RefreshEmitter__FP16GCSENEMY_EmitterP17GCSPOPPLER_Config -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes the three state configs of a popper emitter, walks its fragment
 * table refreshing each troupe, then refreshes the shared effect config.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_1119C0.c.
 */

struct GCSENEMY_Emitter;
struct GCSPOPPLER_Config;

extern void GCSPOPPLER_EvadeRefreshConfig__FP27GCSPOPPLER_EvadeStateConfig(char *p);
extern void GCSPOPPLER_LaunchRefreshConfig__FP28GCSPOPPLER_LaunchStateConfig(char *p);
extern void GCSPOPPLER_FleeRefreshConfig__FP26GCSPOPPLER_FleeStateConfig(char *p);
extern void GCSFRAG_RefreshTroupe__FP14GCSFRAG_TroupePC14GCSFRAG_Config(char *p, char *cfg);
extern void JET_EffectRefreshConfig__FP16JET_EffectConfig(char *p);
extern char D_L24_003A501C[];
extern char D_L24_0025C150[];
extern char D_L24_0035C438[];

void GCSPOPPLER_RefreshEmitter__FP16GCSENEMY_EmitterP17GCSPOPPLER_Config(struct GCSENEMY_Emitter *emitter,
    struct GCSPOPPLER_Config *config)
{
    char *s;
    char *g;
    char *p;
    char *end;
    char *base;
    int count;

    s = (char *)config;
    GCSPOPPLER_EvadeRefreshConfig__FP27GCSPOPPLER_EvadeStateConfig(s + 0x7C);
    GCSPOPPLER_LaunchRefreshConfig__FP28GCSPOPPLER_LaunchStateConfig(s + 0x18);
    GCSPOPPLER_FleeRefreshConfig__FP26GCSPOPPLER_FleeStateConfig(s + 0x50);

    g = D_L24_003A501C;
    count = *(int *)(g + 0x1C);
    p = (char *)*(int *)(g + 0x18);
    end = p + count * 0x68;
    base = D_L24_0025C150;
    while (p != end) {
        GCSFRAG_RefreshTroupe__FP14GCSFRAG_TroupePC14GCSFRAG_Config(p, base);
        p += 0x68;
    }
    JET_EffectRefreshConfig__FP16JET_EffectConfig(D_L24_0035C438);
}
