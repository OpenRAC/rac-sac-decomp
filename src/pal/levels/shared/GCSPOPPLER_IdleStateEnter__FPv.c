/* GCSPOPPLER_IdleStateEnter__FPv -- 224 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_113678.c (commit 3470a58cb).
 */

struct Slot {
    int f00;
    char pad04[0x58 - 0x04];
};

struct Q {
    struct Slot slot[3];
    unsigned int f108;
    unsigned int f10C;
};

typedef struct Data {
    char pad_00[0x74];
    float f74;
    char pad_78[4];
    float f7C;
    char pad_80[0xA4 - 0x80];
    float fA4;
} Data;

typedef struct Obj {
    char pad_00[8];
    float f08;
    float f0C;
    char pad_10[0x110 - 0x10];
    struct Q q;
    char pad_220[0x254 - 0x220];
    Data *data;
    char pad_258[0x2CC - 0x258];
    int w2CC;
} Obj;

extern int rand(void);
extern void GCSENEMY_HoverMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf(void);
extern char *GCSENEMY_MotorBlendActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_vf(struct Q *a0, int a1, float a2);
extern void GCSENEMY_HoverMotorReset__FP31GCSENEMY_HoverMotorInstanceDataPC25GCSENEMY_HoverMotorConfig(char *a, char *b);

static __inline__ unsigned char IsNewest(struct Q *q, int key)
{
    if (q->f10C == 0) {
        return 0;
    }
    return q->slot[(q->f108 + q->f10C - 1) % 3].f00 == key;
}

void GCSPOPPLER_IdleStateEnter__FPv(Obj *o)
{
    Data *d;
    float t;

    d = o->data;
    t = d->f7C + d->fA4 * (float)rand();
    o->f08 = d->f74;
    o->f0C = t;
    if (!IsNewest(&o->q, (int)GCSENEMY_HoverMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf)) {
        GCSENEMY_HoverMotorReset__FP31GCSENEMY_HoverMotorInstanceDataPC25GCSENEMY_HoverMotorConfig(GCSENEMY_MotorBlendActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_vf(&o->q, (int)GCSENEMY_HoverMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf, 1.0f / (0.35f * 25.0f)), (char *)d + 0xC4);
    }
    o->w2CC = 0;
}
