/* func_L03_132C20 -- 392 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pushes a position out of the world with the sphere of its owner and reports the
 * surface it touched, unless that surface is a Moby of the type to ignore.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;   /* 0x00 */
    VEC4 forward; /* 0x10 */
    VEC4 up;      /* 0x20 */
    VEC4 pos;     /* 0x30 */
} MATRIX4;

typedef struct MobyType {
    char pad_00[0x30];
    int id; /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type; /* 0x40 */
} Moby;

typedef struct CollSurfaceInfo {
    VEC3 normal;          /* 0x00 */
    unsigned short flags; /* 0x0C */
    Moby *moby;           /* 0x10 */
    int type;             /* 0x14 */
} CollSurfaceInfo;

typedef struct SphereProps {
    char pad_00[0x1C];
    VEC3 centre;     /* 0x1C */
    float radius;    /* 0x28 */
    char pad_2C[0xC];
    int ignoredType; /* 0x38 */
} SphereProps;

extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern int MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(
    VEC3 *a, VEC3 *b, VEC3 *push, VEC3 *c, float *depth, CollSurfaceInfo *info, const VEC3 *centre, float radius,
    int flags, int arg9, int arg10, unsigned int arg11, int arg12);

static __inline__ void AddVec3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int func_L03_132C20(void *self, VEC3 *pos, int arg2, VEC3 *normal, const MATRIX4 *matrix, const SphereProps *props,
                    CollSurfaceInfo *surface)
{
    VEC3 offset;
    VEC3 centre;
    VEC3 pointA;
    VEC3 pointB;
    VEC3 push;
    CollSurfaceInfo info;
    float depth;

    if (surface != 0) {
        surface->type = 0;
        surface->moby = 0;
    }
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&offset, matrix, &props->centre);
    AddVec3(&centre, &offset, pos);
    if (MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(
            &centre, &pointA, &push, &pointB, &depth, &info, &centre, props->radius, 0x828, 0, 0, 0, 1)) {
        AddVec3(pos, pos, &push);
        if (info.type == 2 && info.moby->type->id == props->ignoredType) {
            return 0;
        }
        if (normal != 0) {
            CopyVec3(normal, &info.normal);
        }
        if (surface != 0) {
            *surface = info;
        }
        return 1;
    }
    return 0;
}
