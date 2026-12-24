/* LWSHRAPNEL_CreateForm__FP15LWSHRAPNEL_FormPC16LWMODEL_MaterialPC10ApeGeomDefifPC4VEC3T5 -- 496 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds one piece of shrapnel from a geometry, or from one part of it, and
 * records its radius, its center and the direction in which it flies away from
 * the origin of the group (a random one when the two points coincide). The flag
 * byte of the model file is saved in a local that nothing reads, and the whole
 * bounding sphere is copied to a local although only its radius is used.
 */

typedef struct VEC3 {
    float x;                /* 0x00 */
    float y;                /* 0x04 */
    float z;                /* 0x08 */
} VEC3;

typedef struct Sphere {
    float x;                /* 0x00 */
    float y;                /* 0x04 */
    float z;                /* 0x08 */
    float radius;           /* 0x0C */
} Sphere;

typedef struct ApeObj {
    char pad_00[0xD0];
    Sphere bounds;          /* 0xD0 */
} ApeObj;

typedef struct LWMODEL_File {
    char pad_00[0x10];
    ApeObj *instance;       /* 0x10 */
    unsigned char flags;    /* 0x14 */
} LWMODEL_File;

typedef struct LWSHRAPNEL_Form {
    LWMODEL_File file;      /* 0x00 */
    float radius;           /* 0x18 */
    VEC3 center;            /* 0x1C */
    VEC3 direction;         /* 0x28 */
} LWSHRAPNEL_Form;

extern int rand(void);
extern float sqrtf(float x);
extern void LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(LWMODEL_File *file, const void *geom);
extern void LWMODEL_FileCreateFromPart__FP12LWMODEL_FilePC10ApeGeomDefi(LWMODEL_File *file, const void *geom, int part);
extern void Sync__6ApeObjbT1(ApeObj *self, int recurse, int force);
extern void MU_RandSeedDirectionVec3__FP4VEC3ff(VEC3 *out, float a, float b);

/* Copies a sphere. */
static __inline__ void CopySphere(Sphere *out, const Sphere *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->radius = in->radius;
}

/* Returns the radius of the bounding sphere of an object. */
static __inline__ float GetBoundingRadius(const ApeObj *object)
{
    Sphere bounds;

    CopySphere(&bounds, &object->bounds);
    return bounds.radius;
}

/* Subtracts two vectors. */
static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* Copies the flag byte of a model file. */
static __inline__ void CopyFlags(unsigned char *out, const unsigned char *in)
{
    *out = *in;
}

/* Finds the unit direction from one point to another; fails when they coincide. */
static __inline__ unsigned char GetDirection(VEC3 *out, const VEC3 *to, const VEC3 *from)
{
    VEC3 delta;
    float length_sq;
    float length;
    float inverse;

    Subtract(&delta, to, from);
    length_sq = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
    if (length_sq < 9.53674316e-07f) {
        return 0;
    }
    length = sqrtf(length_sq);
    inverse = 1.0f / length;
    out->x = inverse * delta.x;
    out->y = inverse * delta.y;
    out->z = inverse * delta.z;
    return 1;
}

void LWSHRAPNEL_CreateForm__FP15LWSHRAPNEL_FormPC16LWMODEL_MaterialPC10ApeGeomDefifPC4VEC3T5(
    LWSHRAPNEL_Form *form, const void *material, const void *geom, int part, float radius,
    const VEC3 *center, const VEC3 *origin)
{
    unsigned char flags;

    CopyFlags(&flags, &form->file.flags);
    if (part < 0) {
        LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(&form->file, geom);
    } else {
        LWMODEL_FileCreateFromPart__FP12LWMODEL_FilePC10ApeGeomDefi(&form->file, geom, part);
    }
    if (form->file.instance != 0) {
        Sync__6ApeObjbT1(form->file.instance, 0, 0);
        form->radius = GetBoundingRadius(form->file.instance) * 0.66f;
    } else {
        form->radius = radius;
    }
    form->center = *center;
    if (!GetDirection(&form->direction, center, origin)) {
        float a = (float)rand();
        float b = (float)rand();

        MU_RandSeedDirectionVec3__FP4VEC3ff(&form->direction, a, b);
    }
}
