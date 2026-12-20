/* GCSLASER_Create__FP17GCSLASER_InstancePC13GCSLASER_Type -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initialises a laser instance from its type: random scaled start values,
 * the oscillator vectors and the flare cluster.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_11DDA0.c.
 */

struct GCSLASER_Config {
    char pad00[0x34];
    float f34;
    float f38;
    char pad3C[4];
    float f40;
    float f44;
    float f48;
    float f4C;
    float f50;
    float f54;
    char pad58[0x24];
    char f7C[4];
};

struct GCSLASER_Type {
    struct GCSLASER_Config *cfg;
};

struct GCSLASER_Instance {
    float f00;
    float f04;
    char pad08[0x18];
    char f20[0x18];
    char f38[0x18];
    int f50;
    float f54;
    char f58[4];
    char pad5C[0x44];
    int fA0;
};

extern int rand(void);
extern void MU_OscillatorResetRandom__FP19MU_OscillatorVectorT0iffff(char *, char *, int, float, float, float, float);
extern void MU_OscillatorResetRandom__FP19MU_OscillatorVectorT0iff(char *, char *, int, float, float);
extern void FLARE_Reset__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(char *, char *, int);

void GCSLASER_Create__FP17GCSLASER_InstancePC13GCSLASER_Type(struct GCSLASER_Instance *self, struct GCSLASER_Type *type)
{
    struct GCSLASER_Config *cfg;
    char tmp[0x20];
    float x;
    float y;
    float z;

    cfg = type->cfg;
    self->fA0 = 0;
    x = cfg->f34;
    self->f00 = x * ((float)rand() * 4.656612873077393e-10f);
    y = cfg->f38;
    self->f04 = y * ((float)rand() * 4.656612873077393e-10f);
    z = (float)rand() * 4.656612873077393e-10f;
    self->f50 = 0;
    self->f54 = z;
    MU_OscillatorResetRandom__FP19MU_OscillatorVectorT0iffff((char *)self + 8, self->f20, 3, cfg->f40, cfg->f44, cfg->f48, cfg->f4C);
    MU_OscillatorResetRandom__FP19MU_OscillatorVectorT0iff(tmp, self->f38, 3, cfg->f50, cfg->f54);
    FLARE_Reset__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(self->f58, cfg->f7C, 2);
}
