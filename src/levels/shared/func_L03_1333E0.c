/* func_L03_1333E0 -- 484 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Probes along the walker's own down axis and, on a surface it can stand on, snaps
 * the position to it and reports the contact.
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

extern const VEC3 G_UpVector;

extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
    float *distance, CollSurfaceInfo *info, const VEC3 *origin, const VEC3 *dir, float length, int flags, int arg7,
    int arg8, unsigned int arg9);
extern void func_L03_132B88(Walker *self, MATRIX4 *matrix, const VEC3 *up);

static __inline__ void AddVec3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void AddScaledVec3(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void NegateVec3(VEC3 *out, const VEC3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ int IsSolid(const CollSurfaceInfo *info)
{
    return !(unsigned char)(info->flags & 1);
}

static __inline__ void Land(Walker *self, MATRIX4 *matrix, const VEC3 *up, const VEC3 *origin, const VEC3 *down,
                            const float *distance)
{
    func_L03_132B88(self, matrix, up);
    AddScaledVec3(&matrix->pos, origin, down, *distance);
}

static __inline__ void ReportContact(Contact *contact, const CollSurfaceInfo *info)
{
    if (contact != 0) {
        contact->type = info->type;
        contact->moby = info->moby;
    }
}

int func_L03_1333E0(Walker *self, MATRIX4 *matrix, const VEC3 *move, int arg3, Contact *contact)
{
    VEC3 origin;
    VEC3 down;
    CollSurfaceInfo info;
    float distance;

    AddVec3(&origin, &matrix->pos, move);
    AddScaledVec3(&origin, &origin, &self->up, 0.3f);
    NegateVec3(&down, &self->up);
    if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&distance, &info, &origin, &down, 0.6f,
                                                                            0x838, 0, 0, 0)
        && IsSolid(&info)) {
        if (info.flags & 4) {
            self->mode = 1;
            Land(self, matrix, &info.normal, &origin, &down, &distance);
            ReportContact(contact, &info);
            return 1;
        }
        if (info.normal.y >= 0.7f) {
            self->mode = 0;
            Land(self, matrix, &G_UpVector, &origin, &down, &distance);
            ReportContact(contact, &info);
            return 1;
        }
    }
    if (contact != 0) {
        contact->type = 0;
    }
    return 0;
}
