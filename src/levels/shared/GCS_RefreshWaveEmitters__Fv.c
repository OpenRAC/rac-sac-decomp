/* GCS_RefreshWaveEmitters__Fv -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes the shared emitter of every kind of wave enemy from the default
 * configuration of that enemy.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_12F460.c.
 */

typedef struct GCSENEMY_Emitter GCSENEMY_Emitter;

extern char D_L24_002272B8[];
extern char g_gcsmini_defaultConfig[];
extern char D_L24_002272E8[];
extern char g_gcsmini_defaultLaunchedConfig[];
extern char D_L24_00227318[];
extern char g_gcsmaxi_defaultConfig[];
extern char D_L24_00227348[];
extern char g_gcscorvette_defaultConfig[];
extern char D_L24_00227378[];
extern char g_gcsbomber_defaultConfig[];
extern char D_L24_002273A8[];
extern char g_gcslancer_defaultConfig[];
extern char D_L24_002273D8[];
extern char g_gcspoppler_defaultConfig[];
extern char D_L24_00227408[];
extern char g_gcstrawler_defaultConfig[];
extern char D_L24_00227438[];
extern char g_gcsmegaRock_defaultConfig[];
extern char D_L24_00227468[];
extern char g_gcsletter_defaultConfig[];

extern void GCSMINI_RefreshEmitter__FP16GCSENEMY_EmitterP14GCSMINI_Config(GCSENEMY_Emitter *emitter, void *config);
extern void GCSMAXI_RefreshEmitter__FP16GCSENEMY_EmitterP14GCSMAXI_Config(GCSENEMY_Emitter *emitter, void *config);
extern void GCSCORVETTE_RefreshEmitter__FP16GCSENEMY_EmitterP18GCSCORVETTE_Config(GCSENEMY_Emitter *emitter, void *config);
extern void GCSBOMBER_RefreshEmitter__FP16GCSENEMY_EmitterP16GCSBOMBER_Config(GCSENEMY_Emitter *emitter, void *config);
extern void GCSLANCER_RefreshEmitter__FP16GCSENEMY_EmitterP16GCSLANCER_Config(GCSENEMY_Emitter *emitter, void *config);
extern void GCSPOPPLER_RefreshEmitter__FP16GCSENEMY_EmitterP17GCSPOPPLER_Config(GCSENEMY_Emitter *emitter, void *config);
extern void GCSTRAWLER_RefreshEmitter__FP16GCSENEMY_EmitterP17GCSTRAWLER_Config(GCSENEMY_Emitter *emitter, void *config);
extern void GCSMEGAROCK_RefreshEmitter__FP16GCSENEMY_EmitterP18GCSMEGAROCK_Config(GCSENEMY_Emitter *emitter, void *config);
extern void GCSLETTER_RefreshEmitter__FP16GCSENEMY_EmitterP16GCSLETTER_Config(GCSENEMY_Emitter *emitter, void *config);

void GCS_RefreshWaveEmitters__Fv(void)
{
    GCSMINI_RefreshEmitter__FP16GCSENEMY_EmitterP14GCSMINI_Config((GCSENEMY_Emitter *)D_L24_002272B8, g_gcsmini_defaultConfig);
    GCSMINI_RefreshEmitter__FP16GCSENEMY_EmitterP14GCSMINI_Config((GCSENEMY_Emitter *)D_L24_002272E8, g_gcsmini_defaultLaunchedConfig);
    GCSMAXI_RefreshEmitter__FP16GCSENEMY_EmitterP14GCSMAXI_Config((GCSENEMY_Emitter *)D_L24_00227318, g_gcsmaxi_defaultConfig);
    GCSCORVETTE_RefreshEmitter__FP16GCSENEMY_EmitterP18GCSCORVETTE_Config((GCSENEMY_Emitter *)D_L24_00227348, g_gcscorvette_defaultConfig);
    GCSBOMBER_RefreshEmitter__FP16GCSENEMY_EmitterP16GCSBOMBER_Config((GCSENEMY_Emitter *)D_L24_00227378, g_gcsbomber_defaultConfig);
    GCSLANCER_RefreshEmitter__FP16GCSENEMY_EmitterP16GCSLANCER_Config((GCSENEMY_Emitter *)D_L24_002273A8, g_gcslancer_defaultConfig);
    GCSPOPPLER_RefreshEmitter__FP16GCSENEMY_EmitterP17GCSPOPPLER_Config((GCSENEMY_Emitter *)D_L24_002273D8, g_gcspoppler_defaultConfig);
    GCSTRAWLER_RefreshEmitter__FP16GCSENEMY_EmitterP17GCSTRAWLER_Config((GCSENEMY_Emitter *)D_L24_00227408, g_gcstrawler_defaultConfig);
    GCSMEGAROCK_RefreshEmitter__FP16GCSENEMY_EmitterP18GCSMEGAROCK_Config((GCSENEMY_Emitter *)D_L24_00227438, g_gcsmegaRock_defaultConfig);
    GCSLETTER_RefreshEmitter__FP16GCSENEMY_EmitterP16GCSLETTER_Config((GCSENEMY_Emitter *)D_L24_00227468, g_gcsletter_defaultConfig);
}
