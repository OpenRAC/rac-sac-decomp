/* LWMODEL_StaticGetBoundingSphere__FP6SpherePC10ApeGeomDef -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the bounding sphere of a geometry, if there is one.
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

void LWMODEL_StaticGetBoundingSphere__FP6SpherePC10ApeGeomDef(Sphere *out, const ApeGeomDef *geom)
{
    if (geom != 0) {
        CopySphere(out, &geom->bounds);
    }
}
