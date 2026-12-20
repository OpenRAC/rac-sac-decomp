/* MAGNABOOTS_CheckGroundCollNormal__FP4VEC4N20P15CollSurfaceInfofffP15PLR_FALL_STATUS -- 412 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Casts a probe ray from a point along the negated direction and reports the first contact point and its kind.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_055730.c (LEVEL_01:0x055730).
 */
typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct CollSurfaceInfo {
    short w0[6];
    unsigned short flags;
    short w1[5];
} CollSurfaceInfo;

typedef struct PLR_FALL_STATUS {
    int status;
} PLR_FALL_STATUS;

extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
    float *outDistance, CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir,
    float length, int flags, int arg7, int arg8, unsigned int arg9);

int MAGNABOOTS_CheckGroundCollNormal__FP4VEC4N20P15CollSurfaceInfofffP15PLR_FALL_STATUS(
    VEC4 *pos, VEC4 *dir, VEC4 *out, CollSurfaceInfo *hit_out, float limit, float start,
    float extra, PLR_FALL_STATUS *kind)
{
    CollSurfaceInfo hit;
    VEC3 origin;
    VEC3 back;
    float t;

    if (kind != 0) {
        kind->status = 4;
    }
    origin.x = pos->x + dir->x * start;
    origin.y = pos->y + dir->y * start;
    origin.z = pos->z + dir->z * start;
    back.x = -dir->x;
    back.y = -dir->y;
    back.z = -dir->z;
    if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
            &t, &hit, &origin, &back, extra, 0x38, 0, 0, 0) == 0) {
        return 4;
    }
    if (hit_out != 0) {
        *hit_out = hit;
    }
    if (kind != 0 && (hit.flags & 4) != 0) {
        kind->status = 3;
    }
    if (!(t - start < limit)) {
        return 1;
    }
    out->x = origin.x + back.x * t;
    out->y = origin.y + back.y * t;
    out->z = origin.z + back.z * t;
    out->w = 1.0f;
    return 0;
}
