/* func_L03_1460A8 -- 1096 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills one segment record of an emitter: its time span, kind and, unless it
 * is the centre segment, random offsets.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_06F4B8.c.
 */
typedef struct {
    unsigned int count;
    char pad_04[0x1C];
    int mode;
    int kind;
    char pad_28[4];
    float f2C;
    float f30;
    char pad_34[8];
    float f3C;
    float f40;
} Cfg;

typedef struct {
    float t0;
    float t1;
    float f08;
    float f0C;
    float f10;
    float f14;
    float f18;
    float f1C;
    float f20;
    unsigned char flag;
    unsigned char idx;
    unsigned char type;
    unsigned char on;
} Seg;

typedef struct {
    char pad_00[0x20];
    Cfg *cfg;
    char pad_24[0xC];
    unsigned char state;
} Obj;

extern int rand(void);
extern Seg *PAR_Emit__FPiP9PAR_Groupi(int *out, Obj *o, int n);

static __inline__ float Rnd(float lo, float hi)
{
    float d;

    d = hi - lo;
    return lo + d * ((float)rand() * 4.6566128730773926e-10f);
}

Seg *func_L03_1460A8(Obj *o, unsigned int idx, unsigned char flag)
{
    Cfg *cfg;
    Seg *s;
    int n;
    float step;

    cfg = o->cfg;
    n = 0;
    s = PAR_Emit__FPiP9PAR_Groupi(&n, o, 1);
    if (s == 0) {
        o->state = 3;
        return 0;
    }
    step = 1.0f / (float)cfg->count;
    if (flag == 1 && cfg->mode == 2) {
        float u = (float)(idx + 1) * step;
        s->t1 = u;
        s->t0 = u - step;
    } else {
        float w = (float)idx * step;
        s->t0 = w;
        s->t1 = w + step;
    }
    if (cfg->kind == 0) {
        s->type = 6;
    } else if (cfg->kind == 4) {
        s->type = 7;
    } else if (cfg->kind == 1) {
        s->type = 3;
    } else if (cfg->kind == 2) {
        if (idx < (unsigned int)((float)cfg->count * 0.5f))
            s->type = 3;
        else
            s->type = 4;
    } else if (cfg->kind == 3) {
        if (idx >= (unsigned int)((float)cfg->count * 0.5f))
            s->type = 3;
        else
            s->type = 4;
    }
    s->flag = flag;
    s->on = 1;
    s->f1C = 0.0f;
    s->f08 = 0.0f;
    s->idx = idx;
    if (idx == cfg->count || (float)idx == (float)cfg->count * 0.5f - 1.0f) {
        s->f10 = s->f0C = s->f14 = s->f18 = s->f20 = 0.0f;
    } else {
        s->f0C = Rnd(-cfg->f30, cfg->f30);
        s->f10 = Rnd(-cfg->f2C, cfg->f2C);
        s->f20 = Rnd(cfg->f3C, cfg->f40);
        s->f14 = Rnd(-cfg->f30, cfg->f30);
        s->f18 = Rnd(-cfg->f2C, cfg->f2C);
    }
    return s;
}
