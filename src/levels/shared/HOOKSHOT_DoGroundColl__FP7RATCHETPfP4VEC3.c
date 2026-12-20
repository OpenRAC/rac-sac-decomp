/* HOOKSHOT_DoGroundColl__FP7RATCHETPfP4VEC3 -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_067908.c (commit 3470a58cb).
 */

typedef struct {
    char pad[0x30];
    float pos[3];
} Obj;
extern float D_L03_00302A44;
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *res, float *q, const float *p, float h, int a, int b);

static __inline__ void Copy3(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

int HOOKSHOT_DoGroundColl__FP7RATCHETPfP4VEC3(Obj *o, float *outY, float *outV)
{
    float p[3];
    float q[8];
    float r[4];

    Copy3(p, o->pos);
    p[1] = p[1] + 0.75f;
    if ((unsigned char)MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(r, q, p, p[1] - D_L03_00302A44, 0x78, 0) == 0)
        return 1;
    *outY = p[1] - r[0];
    Copy3(outV, q);
    if (r[0] - 0.75f < 0.4f)
        return 0;
    return 1;
}
