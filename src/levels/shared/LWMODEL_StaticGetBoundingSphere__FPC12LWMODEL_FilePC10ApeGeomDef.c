/* LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the bounding sphere of a geometry through one static sphere, which
 * keeps its last value when there is no geometry.
 */

typedef struct Sphere {
    float x;                /* 0x00 */
    float y;                /* 0x04 */
    float z;                /* 0x08 */
    float radius;           /* 0x0C */
} Sphere;

typedef struct ApeGeomDef {
    char pad_00[0x30];
    Sphere bounds;          /* 0x30 */
} ApeGeomDef;

/* Copies a sphere. */
static __inline__ void CopySphere(Sphere *out, const Sphere *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->radius = in->radius;
}

extern Sphere D_L01_003AA868;

Sphere *LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(const void *file, const ApeGeomDef *geom)
{
    if (geom != 0) {
        CopySphere(&D_L01_003AA868, &geom->bounds);
    }
    return &D_L01_003AA868;
}
