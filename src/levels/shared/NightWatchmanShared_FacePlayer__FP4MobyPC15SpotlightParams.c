/* NightWatchmanShared_FacePlayer__FP4MobyPC15SpotlightParams -- 404 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the spotlight toward the player and tells whether it points at him.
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

struct SpotlightParams;

extern float sqrtf(float x);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern void NightWatchmanShared_UpdateSpotlightTarget__FP4MobyPC4VEC3(Moby *moby, const VEC3 *dir);
extern void NightWatchmanShared_UpdateSpotlightEffect__FP4MobyPC15SpotlightParams(Moby *moby, const struct SpotlightParams *params);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void NormalizeOr(VEC3 *v, const VEC3 *fallback)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len2 < 9.5367432e-07f) {
        Copy(v, fallback);
    } else {
        inv = 1.0f / sqrtf(len2);
        v->x = inv * v->x;
        v->y = inv * v->y;
        v->z = inv * v->z;
    }
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

int NightWatchmanShared_FacePlayer__FP4MobyPC15SpotlightParams(Moby *moby, const struct SpotlightParams *params)
{
    VEC3 dir;
    VEC3 lamp;
    WatchmanVars *vars = moby->vars;

    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&lamp, &moby->matrix, &vars->lampPos);
    Sub(&dir, ENEMYTARGET_GetTargetPos__FUi(0), &lamp);
    NormalizeOr(&dir, (const VEC3 *)&moby->matrix.row[2]);
    NightWatchmanShared_UpdateSpotlightTarget__FP4MobyPC4VEC3(moby, &dir);
    NightWatchmanShared_UpdateSpotlightEffect__FP4MobyPC15SpotlightParams(moby, params);
    return Dot(&dir, &vars->spotDir) >= 0.98f;
}
