/* SimpleFlash_Emit__FiPC4VEC3fUiffUiT1 -- 284 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits a simple flash particle record for the owner: clears the record,
 * sets its position (or marks it as following the owner when no position is
 * given), its colour and alpha, and derives the per-frame step from the
 * lifetime argument.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0DBFF0.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float a;                    /* 0x00 */
    float b;                    /* 0x04 */
    float c;                    /* 0x08 */
    int d;                      /* 0x0C */
    unsigned int e;             /* 0x10 */
    int f;                      /* 0x14 */
    float g;                    /* 0x18 */
    const VEC3 *h;              /* 0x1C */
    unsigned char i;            /* 0x20 */
    char pad_21[3];
} SimpleFlashSub;

typedef struct {
    char pad_00[8];
    int w08;                    /* 0x08 */
    float pos[3];              /* 0x0C */
    float f18;                  /* 0x18 */
    char pad_1C[4];
    float f20;                  /* 0x20 */
    SimpleFlashSub sub;         /* 0x24 */
    char pad_48[0x24];
} SimpleFlashRec;

extern void *memset(void *p, int c, unsigned int n);
extern SimpleFlashRec *PAR_Emit__FPiii(int *ok, int owner, int n);

void SimpleFlash_Emit__FiPC4VEC3fUiffUiT1(int owner, const VEC3 *pos, float f18,
    unsigned int color, float b, float a, unsigned int e, const VEC3 *h)
{
    int ok;
    SimpleFlashRec *r;
    SimpleFlashSub *p;

    r = PAR_Emit__FPiii(&ok, owner, 1);
    if (ok != 0) {
        memset(r, 0, 0x6C);
        p = &r->sub;
        r->f18 = f18;
        r->f20 = 1.0f;
        r->w08 = color;
        if (pos != 0) {
            r->pos[0] = pos->x;
            r->pos[1] = pos->y;
            r->pos[2] = pos->z;
            p->i = 0;
        } else {
            p->i = 1;
        }
        p->h = h;
        p->d = color >> 24;
        p->c = b;
        p->e = e;
        p->b = a;
        p->a = a;
        p->f = 0;
        p->g = (1.0f / 25.0f) / a;
    }
}
