/* MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib -- 432 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the nearest world contact of a sphere and works out the push that
 * takes the sphere out of it, the pushed centre and the contact distance.
 * Returns 0 when the distance found is the radius itself, 1 otherwise.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_01FBA8.c.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct CollSurfaceInfo {
    VEC3 normal; /* 0x00 */
} CollSurfaceInfo;

extern float fabsf(float x);
extern float MOBYCOLL_IntersectSphereWithWorld__FP4VEC3P15CollSurfaceInfoPC4VEC3fiiiUib(VEC3 *contact, CollSurfaceInfo *surface, const VEC3 *pos, float radius, int a, int b, int c, unsigned int mask, unsigned char flag);

typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool NearlyEqual(float a, float b)
{
    Bool result;

    result.value = fabsf(a - b) <= 0.00001f;
    return result;
}

int MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(VEC3 *out, VEC3 *contact, VEC3 *push, VEC3 *delta, float *distance, CollSurfaceInfo *surface, const VEC3 *pos, float radius, int a, int b, int c, unsigned int mask, unsigned char flag)
{
    float d;
    float k;

    d = MOBYCOLL_IntersectSphereWithWorld__FP4VEC3P15CollSurfaceInfoPC4VEC3fiiiUib(contact, surface, pos, radius, a, b, c, mask, flag);
    if (NearlyEqual(d, radius).value)
        return 0;
    delta->x = contact->x - pos->x;
    delta->y = contact->y - pos->y;
    delta->z = contact->z - pos->z;
    if (d < 0.001f) {
        push->x = radius * surface->normal.x;
        push->y = radius * surface->normal.y;
        push->z = radius * surface->normal.z;
    } else {
        k = 1.0f - radius / d;
        push->x = k * delta->x;
        push->y = k * delta->y;
        push->z = k * delta->z;
    }
    out->x = pos->x + push->x;
    out->y = pos->y + push->y;
    out->z = pos->z + push->z;
    *distance = d;
    return 1;
}
