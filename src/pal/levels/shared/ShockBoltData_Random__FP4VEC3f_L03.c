/* ShockBoltData_Random__FP4VEC3f -- 532 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_16B178.c (commit 3470a58cb).
 */

extern float cosf(float x);
extern float sqrtf(float x);
extern int rand(void);
extern int ShockBoltData_Alloc__Ff(float f);
extern int ShockBoltData_GetPointer__FUi(int h);
extern void Electric_Start__FP13Electric_DataPC15Electric_ConfigPC4VEC3N22(void *a, void *b, float *c, float *d, void *e);

typedef struct {
    char pad0[0x40];
    void *src;
    char pad44[4];
    float pos[3];
    float vel[3];
    float life;
    int pad64;
    int mode;
} Part;

extern char D_L03_002954D8[];
extern char D_L03_002D6EF0[];

int ShockBoltData_Random__FP4VEC3f(float *origin, float speed)
{
    int h;
    Part *p;
    float *v;
    float *q;
    float c;
    float sn;
    float a;
    float w;

    h = ShockBoltData_Alloc__Ff(0.0f);
    p = (Part *)ShockBoltData_GetPointer__FUi(h);
    if (p != 0) {
        v = p->vel;
        v[2] = (float)rand() * 9.313225746154785e-10f - 1.0f;
        a = (float)rand() * 2.925836239953128e-09f - 3.1415927410125732f;
        c = cosf(a);
        sn = sqrtf(1.0f - c * c);
        if (a < 0.0f) {
            sn = -sn;
        }
        w = sqrtf(1.0f - v[2] * v[2]);
        p->vel[0] = c * w;
        v[1] = sn * w;
        q = p->pos;
        p->vel[0] = p->vel[0] * speed;
        v[1] = v[1] * speed;
        v[2] = v[2] * speed;
        p->pos[0] = origin[0] + p->vel[0];
        q[1] = origin[1] + v[1];
        q[2] = origin[2] + v[2];
        p->src = D_L03_002954D8;
        Electric_Start__FP13Electric_DataPC15Electric_ConfigPC4VEC3N22((char *)p + 4, D_L03_002954D8, origin, q, D_L03_002D6EF0);
        p->mode = 2;
        p->life = 7.0f;
    }
    return h;
}
