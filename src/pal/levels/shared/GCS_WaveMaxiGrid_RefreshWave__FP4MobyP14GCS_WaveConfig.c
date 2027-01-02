/* GCS_WaveMaxiGrid_RefreshWave__FP4MobyP14GCS_WaveConfig -- 920 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Exchanges the settings of a Maxi wave grid with its tuning table. A table
 * entry with a value is converted into its setting, and an entry marked as
 * unset is filled from the setting. Units change between seconds and frames
 * and between degrees and radians. When a game flag is set both grid
 * dimensions grow by half and one value is divided by 1.5.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/15_giant_clank_metalis/LEVEL_15_139720.c.
 */

typedef struct {
    char pad_00[0x54];
    float *table_54;
} Obj;

typedef struct {
    float *rotation_00;
} Part;

typedef struct {
    char pad_00[4];
    float f_04;
    int kind_08;
    float f_0C;
    float f_10;
    float f_14;
    float f_18;
    float f_1C;
    float f_20;
    char pad_24[0x10];
    float f_34;
    float f_38;
    char pad_3C[4];
    float f_40;
    char pad_44[0xC];
    float f_50;
    char pad_54[4];
    int f_58;
    float f_5C;
    float f_60;
    int f_64;
    float f_68;
    float f_6C;
    int f_70;
    float f_74;
    float f_78;
} Output;

typedef struct {
    char pad_00[4];
    int *size_04;
    char pad_08[0xC];
    float f_14;
    char pad_18[0xC];
    float f_24;
    Part *part_28;
    Output *output_2C;
    char pad_30[4];
    float f_34;
    char pad_38[0x1C];
    float f_54;
    char pad_58[8];
    float f_60;
    float f_64;
    char pad_68[8];
    float f_70;
    float f_74;
    float f_78;
    float f_7C;
    char pad_80[0x10];
    float f_90;
} Settings;

extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern void GCS_WaveMaxiGrid_Overridevalue__FPiT0(int *dst, int *src);
extern void GCS_WaveMaxiGrid_Overridevalue__FPbPUc(unsigned char *dst, const unsigned char *src);
extern void GCS_WaveMaxiGrid_Overridevalue__FPfT0f(float *dst, float *src, float k);
extern void GCS_WaveMaxiGrid_Overridevalue__FP4VEC3T0f(float *dst, float *src, float k);
extern void GCSMAXI_RefreshEmitter__FP16GCSENEMY_EmitterP14GCSMAXI_Config(void *part, char *output);

void GCS_WaveMaxiGrid_RefreshWave__FP4MobyP14GCS_WaveConfig(Obj *obj, Settings *settings)
{
    unsigned char ranged;
    float *src;
    Output *out;
    Part *part;
    int *size;
    float *rotation;

    src = obj->table_54;
    part = settings->part_28;
    size = settings->size_04;
    out = settings->output_2C;
    rotation = part->rotation_00;
    GCS_WaveMaxiGrid_Overridevalue__FP4VEC3T0f(&settings->f_14, src + 6, 1.0f);
    GCS_WaveMaxiGrid_Overridevalue__FPfT0f(&settings->f_24, src + 2, 25.0f);
    GCS_WaveMaxiGrid_Overridevalue__FP4VEC3T0f(&settings->f_34, src + 9, -1.0f);
    GCS_WaveMaxiGrid_Overridevalue__FP4VEC3T0f(&settings->f_54, src + 9, 1.0f);
    GCS_WaveMaxiGrid_Overridevalue__FPfT0f(&settings->f_60, src + 5, 25.0f);
    GCS_WaveMaxiGrid_Overridevalue__FPfT0f(&settings->f_64, src + 3, 25.0f);
    GCS_WaveMaxiGrid_Overridevalue__FPfT0f(&settings->f_70, src + 14, 0.017453292f);
    GCS_WaveMaxiGrid_Overridevalue__FPfT0f(&settings->f_74, src + 15, 0.017453292f);
    GCS_WaveMaxiGrid_Overridevalue__FPfT0f(&settings->f_78, src + 16, 0.017453292f);
    GCS_WaveMaxiGrid_Overridevalue__FP4VEC3T0f(&settings->f_7C, src + 17, 1.0f);
    GCS_WaveMaxiGrid_Overridevalue__FPfT0f(&settings->f_90, src + 4, 25.0f);
    GCS_WaveMaxiGrid_Overridevalue__FPiT0(size, (int *)(src + 12));
    GCS_WaveMaxiGrid_Overridevalue__FPiT0(size + 1, (int *)(src + 13));
    if (GLOBALVARS_IsInReplayMode__Fv() & 0xFF) {
        size[0] = size[0] * 3 / 2;
        size[1] = size[1] * 3 / 2;
        settings->f_90 = settings->f_90 / 1.5f;
    }
    GCS_WaveMaxiGrid_Overridevalue__FPfT0f(rotation + 1, src + 30, 0.017453292f);
    GCS_WaveMaxiGrid_Overridevalue__FPfT0f(rotation + 2, src + 31, 0.017453292f);
    GCS_WaveMaxiGrid_Overridevalue__FPfT0f(rotation + 3, src + 32, 0.017453292f);
    GCS_WaveMaxiGrid_Overridevalue__FP4VEC3T0f(rotation + 4, src + 27, 1.0f);
    GCS_WaveMaxiGrid_Overridevalue__FPiT0(&out->f_58, (int *)(src + 20));
    GCS_WaveMaxiGrid_Overridevalue__FPfT0f(&out->f_60, src + 21, 25.0f);
    GCS_WaveMaxiGrid_Overridevalue__FPfT0f(&out->f_5C, src + 22, 25.0f);
    GCS_WaveMaxiGrid_Overridevalue__FPiT0(&out->f_64, (int *)(src + 23));
    GCS_WaveMaxiGrid_Overridevalue__FPfT0f(&out->f_6C, src + 24, 25.0f);
    GCS_WaveMaxiGrid_Overridevalue__FPfT0f(&out->f_68, src + 25, 25.0f);
    GCS_WaveMaxiGrid_Overridevalue__FPfT0f(&out->f_74, src + 26, 25.0f);
    out->f_70 = out->f_64;
    out->f_78 = out->f_6C;
    GCS_WaveMaxiGrid_Overridevalue__FPfT0f(&out->f_04, src + 1, 1.0f);
    GCS_WaveMaxiGrid_Overridevalue__FPfT0f(&out->f_0C, src + 33, 1.0f / 25.0f);
    GCS_WaveMaxiGrid_Overridevalue__FPfT0f(&out->f_10, src + 34, (1.0f / 25.0f) * (1.0f / 25.0f));
    GCS_WaveMaxiGrid_Overridevalue__FPbPUc(&ranged, (unsigned char *)(src + 35));
    if (ranged) {
        out->kind_08 = 2;
        GCS_WaveMaxiGrid_Overridevalue__FPfT0f(&out->f_34, src + 36, 1.0f / 25.0f);
        GCS_WaveMaxiGrid_Overridevalue__FPfT0f(&out->f_38, src + 37, (1.0f / 25.0f) * (1.0f / 25.0f));
        GCS_WaveMaxiGrid_Overridevalue__FP4VEC3T0f(&out->f_40, src + 40, 1.0f);
    } else {
        out->kind_08 = 1;
        GCS_WaveMaxiGrid_Overridevalue__FPfT0f(&out->f_14, src + 36, 1.0f / 25.0f);
        GCS_WaveMaxiGrid_Overridevalue__FPfT0f(&out->f_18, src + 37, (1.0f / 25.0f) * (1.0f / 25.0f));
        GCS_WaveMaxiGrid_Overridevalue__FPfT0f(&out->f_1C, src + 38, 0.017453292f);
        GCS_WaveMaxiGrid_Overridevalue__FPfT0f(&out->f_20, src + 39, 0.017453292f);
    }
    GCS_WaveMaxiGrid_Overridevalue__FPfT0f(&out->f_50, src + 43, 25.0f);
    GCSMAXI_RefreshEmitter__FP16GCSENEMY_EmitterP14GCSMAXI_Config(part, (char *)out);
}
