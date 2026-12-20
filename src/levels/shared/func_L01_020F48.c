/* func_L01_020F48 -- 884 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the staged records (matrix block plus per-record fields and an
 * optional payload) into the three destination arrays, then the raw buffer
 * when requested.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_018848.c.
 */
typedef struct Mat {
    float f[16];
} Mat;

typedef struct DstA {
    Mat mat;
    char pad_40[4];
    unsigned char b44;
    unsigned char b45;
    char pad_46[0xE];
    void *p54;
    char pad_58[4];
    int f5C;
    char pad_60[4];
    int f64;
    char pad_68[0x13];
    unsigned char b7B;
    char pad_7C[4];
} DstA;

typedef struct Mod {
    char pad_00[0xC];
    DstA *dst;
    char pad_10[0x28];
    int size;
    int count;
    char pad_40[0x10];
} Mod;

typedef struct SrcA {
    Mat mat;
    void *p40;
    int f44;
    int f48;
    unsigned char b4c;
    unsigned char b4d;
    unsigned char b4e;
    char pad_4F;
} SrcA;

typedef struct SrcB {
    Mat mat;
    int f40;
    unsigned char b44;
    char pad_45[3];
} SrcB;

typedef struct DstB {
    Mat mat;
    char pad_40[0x1C];
    int f5C;
    char pad_60;
    unsigned char b61;
    unsigned char b62;
    unsigned char b63;
} DstB;

typedef struct SrcC {
    Mat mat;
    unsigned char b40;
    char pad_41[3];
} SrcC;

typedef struct DstC {
    Mat mat;
    char pad_40[0x11];
    unsigned char b51;
    char pad_52;
    unsigned char b53;
} DstC;

typedef struct Hdr {
    char pad_00[0x1C];
    DstC *dstC;
    int nC;
    char pad_24[8];
    DstB *dstB;
    int nB;
    Mod *mods;
    int nmods;
    char pad_3C[0xC];
    unsigned int size;
} Hdr;

typedef struct Pack {
    SrcA *a;
    SrcB *b;
    SrcC *c;
    void *src;
    void *dst;
} Pack;

extern Hdr *G_UberBOG;
extern Pack *D_L01_0024D44C;
extern unsigned char D_L01_0024D228;
extern void *memcpy(void *d, const void *s, unsigned int n);

void func_L01_020F48(void)
{
    Mod *m;
    Mod *mend;
    DstA *a;
    DstA *aend;
    SrcA *sa;
    SrcB *sb;
    SrcB *sbend;
    DstB *b;
    SrcC *sc;
    SrcC *scend;
    DstC *c;
    unsigned int n;

    m = G_UberBOG->mods;
    sa = D_L01_0024D44C->a;
    mend = m + G_UberBOG->nmods;
    for (; m < mend; m++) {
        a = m->dst;
        aend = a + m->count;
        for (; a < aend; a++) {
            a->mat = sa->mat;
            a->f5C = sa->f44;
            a->f64 = sa->f48;
            a->b45 = sa->b4c;
            a->b44 = sa->b4d;
            a->b7B = sa->b4e;
            if (sa->p40 != 0)
                memcpy(a->p54, sa->p40, m->size);
            sa++;
        }
    }
    sb = D_L01_0024D44C->b;
    sbend = sb + G_UberBOG->nB;
    b = G_UberBOG->dstB;
    for (; sb < sbend; sb++) {
        b->mat = sb->mat;
        b->f5C = sb->f40;
        b->b61 = sb->b44;
        b->b63 = 0xFF;
        b = (DstB *)((char *)b + (b->b62 * 8 + 0x64));
    }
    sc = D_L01_0024D44C->c;
    scend = sc + G_UberBOG->nC;
    c = G_UberBOG->dstC;
    for (; sc < scend; sc++) {
        c->mat = sc->mat;
        c->b53 = sc->b40;
        c = (DstC *)((char *)c + (c->b51 * 8 + 0x54));
    }
    n = ((G_UberBOG->size + 0x1F) & 0xFFFFFFE0) >> 3;
    if (D_L01_0024D228 != 0)
        memcpy(D_L01_0024D44C->dst, D_L01_0024D44C->src, n);
}
