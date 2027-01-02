/* GCS_WaveLancerGrid_RefreshWave__FP4MobyP14GCS_WaveConfig -- 864 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Exchanges the settings of a Lancer wave grid with its tuning table. A table
 * entry with a value is converted into its setting, and an entry marked as
 * unset is filled from the setting. Units change between seconds and frames
 * and between degrees and radians. When a game flag is set both grid
 * dimensions grow by half and one value is divided by 1.5.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/15_giant_clank_metalis/LEVEL_15_138FA8.c.
 */

typedef struct Obj Obj;

typedef struct Src {
    char pad_00[0x54];
    float *table_54;
} Src;

typedef struct Blk {
    float *aux;
} Blk;

typedef struct Cfg {
    char pad_00[4];
    int *size;
    char pad_08[0xC];
    float f14;
    char pad_18[0xC];
    float f24;
    Blk *blk;
    float *out;
    char pad_30[4];
    float f34;
    char pad_38[0x1C];
    float f54;
    char pad_58[8];
    float f60;
    float f64;
    char pad_68[8];
    float f70;
    float f74;
    float f78;
    float f7c;
    char pad_80[0x10];
    float f90;
} Cfg;

extern void GCS_WaveLancerGrid_Overridevalue__FPfT0f(float *setting, float *entry, float k);
extern void GCS_WaveLancerGrid_Overridevalue__FP4VEC3T0f(float *setting, float *entry, float k);
extern void GCS_WaveLancerGrid_Overridevalue__FPiT0(int *setting, int *entry);
extern void GCSLANCER_RefreshEmitter__FP16GCSENEMY_EmitterP16GCSLANCER_Config(int a0, Obj *s2);
extern int GLOBALVARS_IsInReplayMode__Fv(void);

void GCS_WaveLancerGrid_RefreshWave__FP4MobyP14GCS_WaveConfig(Src *src, Cfg *cfg)
{
    Blk *blk;
    float *out;
    float *table;
    int *size;
    float *aux;
    unsigned char enlarged;

    blk = cfg->blk;
    out = cfg->out;
    table = src->table_54;
    size = cfg->size;
    aux = blk->aux;
    out[0] = 0.0f;
    GCS_WaveLancerGrid_Overridevalue__FP4VEC3T0f(&cfg->f14, table + 7, 1.0f);
    GCS_WaveLancerGrid_Overridevalue__FPfT0f(&cfg->f24, table + 3, 25.0f);
    GCS_WaveLancerGrid_Overridevalue__FP4VEC3T0f(&cfg->f34, table + 10, -1.0f);
    GCS_WaveLancerGrid_Overridevalue__FP4VEC3T0f(&cfg->f54, table + 10, 1.0f);
    GCS_WaveLancerGrid_Overridevalue__FPfT0f(&cfg->f60, table + 6, 25.0f);
    GCS_WaveLancerGrid_Overridevalue__FPfT0f(&cfg->f64, table + 4, 25.0f);
    GCS_WaveLancerGrid_Overridevalue__FPfT0f(&cfg->f70, table + 15, 0.017453292f);
    GCS_WaveLancerGrid_Overridevalue__FPfT0f(&cfg->f74, table + 16, 0.017453292f);
    GCS_WaveLancerGrid_Overridevalue__FPfT0f(&cfg->f78, table + 17, 0.017453292f);
    GCS_WaveLancerGrid_Overridevalue__FP4VEC3T0f(&cfg->f7c, table + 18, 1.0f);
    GCS_WaveLancerGrid_Overridevalue__FPfT0f(&cfg->f90, table + 5, 25.0f);
    GCS_WaveLancerGrid_Overridevalue__FPiT0(size, (int *)(table + 13));
    GCS_WaveLancerGrid_Overridevalue__FPiT0(size + 1, (int *)(table + 14));
    enlarged = GLOBALVARS_IsInReplayMode__Fv();
    if (enlarged) {
        size[0] = (size[0] * 3) / 2;
        size[1] = (size[1] * 3) / 2;
        cfg->f90 = cfg->f90 / 1.5f;
    }
    GCS_WaveLancerGrid_Overridevalue__FPfT0f(aux + 1, table + 24, 0.017453292f);
    GCS_WaveLancerGrid_Overridevalue__FPfT0f(aux + 2, table + 25, 0.017453292f);
    GCS_WaveLancerGrid_Overridevalue__FPfT0f(aux + 3, table + 26, 0.017453292f);
    GCS_WaveLancerGrid_Overridevalue__FP4VEC3T0f(aux + 4, table + 21, 1.0f);
    GCS_WaveLancerGrid_Overridevalue__FPfT0f(out + 1, table + 1, 1.0f);
    GCS_WaveLancerGrid_Overridevalue__FPfT0f(out + 2, table + 2, 1.0f);
    GCS_WaveLancerGrid_Overridevalue__FPfT0f(out + 3, table + 27, 1.0f / 25.0f);
    GCS_WaveLancerGrid_Overridevalue__FPfT0f(out + 4, table + 28, (1.0f / 25.0f) * (1.0f / 25.0f));
    if (out[4] < out[3] * (1.0f / 25.0f))
        out[4] = out[3] * (1.0f / 25.0f);
    GCS_WaveLancerGrid_Overridevalue__FPfT0f(out + 5, table + 29, 1.0f / 25.0f);
    GCS_WaveLancerGrid_Overridevalue__FPfT0f(out + 6, table + 30, (1.0f / 25.0f) * (1.0f / 25.0f));
    GCS_WaveLancerGrid_Overridevalue__FPfT0f(out + 7, table + 31, 0.017453292f);
    GCS_WaveLancerGrid_Overridevalue__FPfT0f(out + 8, table + 32, 0.017453292f);
    GCS_WaveLancerGrid_Overridevalue__FPfT0f(out + 13, table + 33, 25.0f);
    GCS_WaveLancerGrid_Overridevalue__FPfT0f(out + 14, table + 34, 25.0f);
    GCS_WaveLancerGrid_Overridevalue__FP4VEC3T0f(out + 15, table + 35, 1.0f);
    GCS_WaveLancerGrid_Overridevalue__FPfT0f(out + 18, table + 38, 1.0f / 25.0f);
    GCS_WaveLancerGrid_Overridevalue__FPfT0f(out + 19, table + 39, (1.0f / 25.0f) * (1.0f / 25.0f));
    GCS_WaveLancerGrid_Overridevalue__FPfT0f(out + 20, table + 40, 1.0f);
    GCS_WaveLancerGrid_Overridevalue__FPfT0f(out + 21, table + 41, 1.0f);
    GCS_WaveLancerGrid_Overridevalue__FPfT0f(out + 22, table + 42, 1.0f);
    GCSLANCER_RefreshEmitter__FP16GCSENEMY_EmitterP16GCSLANCER_Config((int)blk, (Obj *)out);
}
