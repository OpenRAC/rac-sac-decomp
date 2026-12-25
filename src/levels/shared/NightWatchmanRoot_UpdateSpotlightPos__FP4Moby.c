/* NightWatchmanRoot_UpdateSpotlightPos__FP4Moby -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places the spotlight a fixed offset away from the lamp, in the frame of the
 * direction it shines in.
 */

typedef struct VEC3 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
    float w;                                /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                            /* 0x00 */
} MATRIX4;

typedef struct MATRIX43 {
    VEC3 row[4];                            /* 0x00 */
} MATRIX43;

typedef struct WatchmanVars {
    char pad_00[0x08];
    VEC3 spotPos;                           /* 0x08 */
    VEC3 spotDir;                           /* 0x14 */
    VEC3 lampPos;                           /* 0x20 */
} WatchmanVars;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[0x18];
    WatchmanVars *vars;                     /* 0x58 */
} Moby;

extern const VEC3 D_L01_002AED00;

extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void LookAlong(MATRIX43 *m, const VEC3 *dir)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&m->row[0], &m->row[1], dir);
    Copy(&m->row[2], dir);
}

void NightWatchmanRoot_UpdateSpotlightPos__FP4Moby(Moby *moby)
{
    VEC3 lamp;
    MATRIX43 frame;
    WatchmanVars *vars = moby->vars;

    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&lamp, &moby->matrix, &vars->lampPos);
    LookAlong(&frame, &vars->spotDir);
    Copy(&frame.row[3], &lamp);
    VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&vars->spotPos, &frame, &D_L01_002AED00);
}
