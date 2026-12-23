/* GCSWORLD_SetOrigin__FPC5DVEC3b -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the world origin: stores the new position in double and single
 * precision, and the offset from the reference origin.
 */

typedef struct DVEC3 {
    double x;
    double y;
    double z;
} DVEC3;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct World {
    DVEC3 origin;               /* 0x000 */
    DVEC3 baseOrigin;           /* 0x018 */
    VEC3 position;              /* 0x030 */
    char pad_03C[0x9C];
    VEC3 offset;                /* 0x0D8 */
    char pad_0E4[0x88];
    unsigned char field_16C;    /* 0x16C */
} World;

extern World g_gcs_world;

static __inline__ void SubDVec(DVEC3 *out, const DVEC3 *a, const DVEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void SetVec(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

void GCSWORLD_SetOrigin__FPC5DVEC3b(const DVEC3 *origin, int enable)
{
    DVEC3 delta;
    float x;
    float y;
    float z;

    g_gcs_world.origin = *origin;
    x = (float)g_gcs_world.origin.x;
    y = (float)g_gcs_world.origin.y;
    z = (float)g_gcs_world.origin.z;
    SetVec(&g_gcs_world.position, x, y, z);
    SubDVec(&delta, origin, &g_gcs_world.baseOrigin);
    x = (float)delta.x;
    y = (float)delta.y;
    z = (float)delta.z;
    SetVec(&g_gcs_world.offset, x, y, z);
    g_gcs_world.field_16C = enable;
}
