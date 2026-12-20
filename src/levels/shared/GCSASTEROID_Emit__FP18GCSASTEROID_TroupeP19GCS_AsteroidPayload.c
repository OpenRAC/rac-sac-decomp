/* GCSASTEROID_Emit__FP18GCSASTEROID_TroupeP19GCS_AsteroidPayload -- 436 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills a freshly obtained record from an asteroid payload and its troupe,
 * and creates a hidden model object for it when the troupe has a source.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_0F9CC8.c.
 */

struct Mat43 {
    float m[9];
    float t[3];
};

struct Shot {
    char pad_00[0x0C];
    struct Mat43 mat_0C;
    float f_3C;
    char pad_40[0x4C - 0x40];
    float f_4C;
};

struct VtblEntry {
    short delta;                /* 0x0 */
    short index;                /* 0x2 */
    void *(*func)(void *, int); /* 0x4 */
};

struct Source {
    char pad_00[0x0C];
    struct VtblEntry *vtbl;     /* 0x0C */
};

struct Troupe {
    char pad_00[0x30];
    struct Source *src;         /* 0x30 */
    char pad_34[4];
    float f_38;
    int w_3C;
};

struct Rec {
    struct Mat43 mat_00;
    float v_30[3];
    struct Shot *p_3C;
    float f_40;
    float f_44;
    float f_48;
    int w_4C;
    char *p_50;
    void *obj;                  /* 0x54 */
};

struct Probe {
    int w_00;
};

struct Glob {
    float v_00[3];
    char pad_0C[0x9C - 0x0C];
    float v_9C[3];
};

extern struct Glob D_L24_003A3060;
extern char D_L24_0025AC80[];
extern char D_L24_0025AC58[];

extern struct Rec *ACTOR_Emit__FPiP12ACTOR_Troupei(int *ok, struct Troupe *t, int n);
extern void SetVisible__6ApeObjbT1(void *obj, int a, int b);

static __inline__ void SubVec(float *d, float *a, float *b)
{
    d[0] = a[0] - b[0];
    d[1] = a[1] - b[1];
    d[2] = a[2] - b[2];
}

void GCSASTEROID_Emit__FP18GCSASTEROID_TroupeP19GCS_AsteroidPayload(struct Troupe *s, struct Shot *p)
{
    struct Probe pr;
    struct Rec *r;

    r = ACTOR_Emit__FPiP12ACTOR_Troupei(&pr.w_00, s, 1);
    if (pr.w_00 == 0) {
        return;
    }
    SubVec(r->v_30, p->mat_0C.t, D_L24_003A3060.v_00);
    SubVec(r->v_30, r->v_30, D_L24_003A3060.v_9C);
    r->mat_00 = p->mat_0C;
    r->f_40 = 1.0e30f;
    r->p_3C = p;
    r->f_44 = p->f_3C;
    r->f_48 = s->f_38 * p->f_4C;
    r->w_4C = s->w_3C;
    r->p_50 = r->w_4C != 0 ? D_L24_0025AC80 : D_L24_0025AC58;
    if (s->src != 0) {
        struct VtblEntry *e = &s->src->vtbl[10];
        r->obj = e->func((char *)s->src + e->delta, 5);
        SetVisible__6ApeObjbT1(r->obj, 0, 0);
    } else {
        r->obj = 0;
    }
}
