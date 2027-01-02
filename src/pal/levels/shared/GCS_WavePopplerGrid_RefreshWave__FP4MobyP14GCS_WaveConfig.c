/* GCS_WavePopplerGrid_RefreshWave__FP4MobyP14GCS_WaveConfig -- 1128 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Reads a serialized settings record into the runtime wave config; in replay
 * mode the grid is enlarged on a random axis and the spacing rescaled.
 */

typedef struct Dims { int w, h, id, slot; } Dims;
typedef struct Moby {
    char p0[0x54];
    char *src;
} Moby;

struct GCS_WaveConfig;
typedef void (*GridCellCallback)(struct GCS_WaveConfig *config, int cell_index);

extern void GCS_WavePopplerGrid_OverrideValue__FPbPUc(unsigned char *out, void *src);
extern void GCS_WavePopplerGrid_OverrideValue__FP4VEC3T0f(void *dst, void *src, float f);
extern void GCS_WavePopplerGrid_OverrideValue__FPfT0f(void *dst, void *src, float f);
extern void GCS_WavePopplerGrid_OverrideValue__FPiT0(void *dst, void *src);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern int rand(void);
extern int GCS_GetWaveIndex__FP4Moby(Moby *o);
extern void GCSPOPPLER_RefreshEmitter__FP16GCSENEMY_EmitterP17GCSPOPPLER_Config(void *emitter, char *config);
extern void GCS_WavePopplerGrid_StartWaveFromCorvette__FPC14GCS_WaveConfigi(struct GCS_WaveConfig *config, int cell_index);
extern void GCS_StartWaveGrid__FPC14GCS_WaveConfigi(struct GCS_WaveConfig *config, int cell_index);

#define FL(p, o) (*(float *)((char *)(p) + (o)))

void GCS_WavePopplerGrid_RefreshWave__FP4MobyP14GCS_WaveConfig(Moby *self, char *cfg)
{
    unsigned char flag;
    unsigned char flag2;
    char *src;
    Dims *dims;
    char *out;
    char *list;
    char *lst;
    unsigned seed;
    int area;
    float oldarea, newarea, ratio, k;
    int v;

    list = *(char **)(cfg + 0x28);
    src = self->src;
    dims = *(Dims **)(cfg + 4);
    out = *(char **)(cfg + 0x2C);
    lst = *(char **)list;
    flag = 0;
    GCS_WavePopplerGrid_OverrideValue__FPbPUc(&flag, src + 0x24);
    *(int *)out = flag != 0;
    GCS_WavePopplerGrid_OverrideValue__FP4VEC3T0f(cfg + 0x14, src + 0x28, 1.0f);
    GCS_WavePopplerGrid_OverrideValue__FPfT0f(cfg + 0x24, src + 0x14, 25.0f);
    GCS_WavePopplerGrid_OverrideValue__FP4VEC3T0f(cfg + 0x34, src + 0x34, -1.0f);
    GCS_WavePopplerGrid_OverrideValue__FP4VEC3T0f(cfg + 0x54, src + 0x34, 1.0f);
    GCS_WavePopplerGrid_OverrideValue__FPfT0f(cfg + 0x60, src + 0x20, 25.0f);
    GCS_WavePopplerGrid_OverrideValue__FPfT0f(cfg + 0x64, src + 0x18, 25.0f);
    GCS_WavePopplerGrid_OverrideValue__FPfT0f(cfg + 0x70, src + 0x48, 0.01745329238474369f);
    GCS_WavePopplerGrid_OverrideValue__FPfT0f(cfg + 0x74, src + 0x4C, 0.01745329238474369f);
    GCS_WavePopplerGrid_OverrideValue__FPfT0f(cfg + 0x78, src + 0x50, 0.01745329238474369f);
    GCS_WavePopplerGrid_OverrideValue__FP4VEC3T0f(cfg + 0x7C, src + 0x54, 1.0f);
    GCS_WavePopplerGrid_OverrideValue__FPfT0f(cfg + 0x90, src + 0x1C, 25.0f);
    GCS_WavePopplerGrid_OverrideValue__FPiT0(dims, src + 0x40);
    GCS_WavePopplerGrid_OverrideValue__FPiT0((char *)dims + 4, src + 0x44);
    if (GLOBALVARS_IsInReplayMode__Fv() & 0xFF) {
        area = dims->w * dims->h;
        seed = rand();
        if (seed > 0x3FFFFFFF) {
            dims->w = dims->w * 2;
            dims->h = (dims->h * 3) / 2;
        } else {
            dims->h = dims->h * 2;
            dims->w = (dims->w * 3) / 2;
        }
        oldarea = (float)area;
        newarea = (float)(dims->w * dims->h);
        ratio = newarea / oldarea;
        k = 1.0f / ratio;
        FL(cfg, 0x90) = FL(cfg, 0x90) * k;
        FL(cfg, 0x40) = FL(cfg, 0x40) * k;
        FL(cfg, 0x60) = FL(cfg, 0x60) * k;
    }
    GCS_WavePopplerGrid_OverrideValue__FPfT0f(lst + 4, src + 0x6C, 0.01745329238474369f);
    GCS_WavePopplerGrid_OverrideValue__FPfT0f(lst + 8, src + 0x70, 0.01745329238474369f);
    GCS_WavePopplerGrid_OverrideValue__FPfT0f(lst + 0xC, src + 0x74, 0.01745329238474369f);
    GCS_WavePopplerGrid_OverrideValue__FP4VEC3T0f(lst + 0x10, src + 0x60, 1.0f);
    GCS_WavePopplerGrid_OverrideValue__FPiT0(out + 8, src + 0x10);
    GCS_WavePopplerGrid_OverrideValue__FPfT0f(out + 4, src + 0xC, 1.0f);
    GCS_WavePopplerGrid_OverrideValue__FPfT0f(out + 0xC, src + 0x78, 1.0f / 25.0f);
    GCS_WavePopplerGrid_OverrideValue__FPfT0f(out + 0x10, src + 0x7C, (1.0f / 25.0f) * (1.0f / 25.0f));
    if (FL(out, 0x10) < FL(out, 0xC) * (1.0f / 25.0f))
        FL(out, 0x10) = FL(out, 0xC) * (1.0f / 25.0f);
    GCS_WavePopplerGrid_OverrideValue__FPfT0f(out + 0x50, src + 0x80, 1.0f / 25.0f);
    GCS_WavePopplerGrid_OverrideValue__FPfT0f(out + 0x54, src + 0x84, (1.0f / 25.0f) * (1.0f / 25.0f));
    GCS_WavePopplerGrid_OverrideValue__FPfT0f(out + 0x5C, src + 0x88, 0.01745329238474369f);
    GCS_WavePopplerGrid_OverrideValue__FPfT0f(out + 0x60, src + 0x8C, 0.01745329238474369f);
    GCS_WavePopplerGrid_OverrideValue__FPfT0f(out + 0x74, src + 0x90, 25.0f);
    GCS_WavePopplerGrid_OverrideValue__FPfT0f(out + 0x78, src + 0x94, 25.0f);
    GCS_WavePopplerGrid_OverrideValue__FPfT0f(out + 0x7C, src + 0x98, 25.0f);
    GCS_WavePopplerGrid_OverrideValue__FPfT0f(out + 0x80, src + 0x9C, 25.0f);
    GCS_WavePopplerGrid_OverrideValue__FP4VEC3T0f(out + 0x84, src + 0xA0, 1.0f);
    GCS_WavePopplerGrid_OverrideValue__FPfT0f(out + 0x90, src + 0xAC, 1.0f / 25.0f);
    GCS_WavePopplerGrid_OverrideValue__FPfT0f(out + 0x94, src + 0xB0, (1.0f / 25.0f) * (1.0f / 25.0f));
    GCS_WavePopplerGrid_OverrideValue__FPfT0f(out + 0x98, src + 0xB4, 1.0f);
    GCS_WavePopplerGrid_OverrideValue__FPfT0f(out + 0x9C, src + 0xB8, 25.0f);
    GCS_WavePopplerGrid_OverrideValue__FPfT0f(out + 0xA0, src + 0xBC, 25.0f);
    v = GCS_GetWaveIndex__FP4Moby(*(Moby **)(src + 4));
    dims->id = v;
    if (v != -1) {
        GCS_WavePopplerGrid_OverrideValue__FPbPUc(&flag2, src + 8);
        dims->slot = 0;
        *(GridCellCallback *)(cfg + 8) = GCS_WavePopplerGrid_StartWaveFromCorvette__FPC14GCS_WaveConfigi;
    } else {
        *(GridCellCallback *)(cfg + 8) = GCS_StartWaveGrid__FPC14GCS_WaveConfigi;
    }
    GCSPOPPLER_RefreshEmitter__FP16GCSENEMY_EmitterP17GCSPOPPLER_Config(list, out);
}
