/* Level08Turret_CanEnemySeeHero__FP4MobyT0PC7MATRIX4PC4VEC3PC12Alert_ConfigbUi -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the default sight test of an enemy from the turret's eye, a fixed
 * point in front of the given matrix.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Moby Moby;
typedef struct Alert_Config Alert_Config;

extern const VEC4 D_L22_002BB1F0;

extern void VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(VEC4 *out, const MATRIX4 *m, const VEC4 *v);
extern Moby *ENEMYTARGET_GetTargetMoby__FUi(unsigned int index);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC4bT2(const Moby *moby, VEC4 *pos, int a, int b);
extern int Alert_CanEnemySeeHeroDefault__FP4MobyT0PC7MATRIX4PC4VEC3PC12Alert_ConfigbUi(
    Moby *enemy, Moby *alert, const MATRIX4 *eye, const VEC3 *pos, const Alert_Config *config,
    int flag, unsigned int mask);

static __inline__ void SetMatrix(MATRIX4 *m, float zx, float zy, float zz, float zw, float xx,
                                 float xy, float xz, float xw, float yx, float yy, float yz,
                                 float yw, float px, float py, float pz, float pw)
{
    m->row[2].x = zx;
    m->row[2].y = zy;
    m->row[2].z = zz;
    m->row[2].w = zw;
    m->row[0].x = xx;
    m->row[0].y = xy;
    m->row[0].z = xz;
    m->row[0].w = xw;
    m->row[1].x = yx;
    m->row[1].y = yy;
    m->row[1].z = yz;
    m->row[1].w = yw;
    m->row[3].x = px;
    m->row[3].y = py;
    m->row[3].z = pz;
    m->row[3].w = pw;
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    SetMatrix(out, in->row[2].x, in->row[2].y, in->row[2].z, in->row[2].w, in->row[0].x,
              in->row[0].y, in->row[0].z, in->row[0].w, in->row[1].x, in->row[1].y, in->row[1].z,
              in->row[1].w, in->row[3].x, in->row[3].y, in->row[3].z, in->row[3].w);
}

int Level08Turret_CanEnemySeeHero__FP4MobyT0PC7MATRIX4PC4VEC3PC12Alert_ConfigbUi(
    Moby *enemy, Moby *alert, const MATRIX4 *eye, const VEC3 *pos, const Alert_Config *config,
    int flag, unsigned int mask)
{
    MATRIX4 turretEye;
    VEC4 target;

    CopyMatrix(&turretEye, eye);
    VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&turretEye.row[3], eye, &D_L22_002BB1F0);
    MOBY_GetMobyTargetPos__FPC4MobyP4VEC4bT2(ENEMYTARGET_GetTargetMoby__FUi(0), &target, 0, 1);
    return Alert_CanEnemySeeHeroDefault__FP4MobyT0PC7MATRIX4PC4VEC3PC12Alert_ConfigbUi(
        enemy, alert, &turretEye, pos, config, flag, mask);
}
