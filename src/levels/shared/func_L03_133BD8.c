/* func_L03_133BD8 -- 492 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the walker and, while it is not airborne, looks for ground below: when it is
 * close enough the position snaps to it and the contact is reported.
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
    VEC3 pos;     /* 0x30 */
    float posW;   /* 0x3C */
} MATRIX4;

typedef struct Moby Moby;

typedef struct CollSurfaceInfo {
    VEC3 normal;          /* 0x00 */
    unsigned short flags; /* 0x0C */
    Moby *moby;           /* 0x10 */
    int type;             /* 0x14 */
} CollSurfaceInfo;

typedef struct Contact {
    int type;   /* 0x00 */
    Moby *moby; /* 0x04 */
} Contact;

typedef struct Walker {
    char pad_00[0xC];
    VEC3 up; /* 0x0C */
    char pad_18[0x24];
    float airTime; /* 0x3C */
    int mode;      /* 0x40 */
} Walker;

extern float D_L03_00302A44;

extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
    float *distance, CollSurfaceInfo *info, const VEC3 *origin, float length, int flags, int arg5);
extern void func_L03_132B88(Walker *self, MATRIX4 *matrix, const VEC3 *up);

static __inline__ void AddToVec3(VEC3 *v, const VEC3 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

static __inline__ void AddHorizontal(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->z = a->z + b->z;
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ int IsSolid(const CollSurfaceInfo *info)
{
    return !(unsigned char)(info->flags & 1);
}

static __inline__ unsigned char FindGround(float *distance, CollSurfaceInfo *info, const VEC3 *origin, float length)
{
    return MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(distance, info, origin, length, 0x838, 0);
}

int func_L03_133BD8(Walker *self, MATRIX4 *matrix, const VEC3 *move, int arg3, Contact *contact)
{
    VEC3 origin;
    CollSurfaceInfo info;
    float distance;
    float reach;

    if (self->airTime > 0.0f) {
        AddToVec3(&matrix->pos, move);
        if (contact != 0) {
            contact->type = 0;
        }
        return 1;
    }
    AddHorizontal(&origin, &matrix->pos, move);
    origin.y = matrix->pos.y;
    reach = 0.3f - move->y;
    if (FindGround(&distance, &info, &origin, matrix->pos.y - D_L03_00302A44)
        && IsSolid(&info) && distance <= reach) {
        if (info.flags & 4) {
            self->mode = 5;
            func_L03_132B88(self, matrix, &info.normal);
        } else {
            self->mode = 6;
        }
        CopyVec3(&matrix->pos, &origin);
        matrix->pos.y -= distance;
        if (contact != 0) {
            contact->type = info.type;
            contact->moby = info.moby;
        }
        return 1;
    }
    if (contact != 0) {
        contact->type = 0;
    }
    AddToVec3(&matrix->pos, move);
    return 1;
}
