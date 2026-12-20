/* DISPLAY_ClipRayByFrustum__FPfT0PC4VEC3T2ff -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clips a ray interval against the current visibility frustum planes, using
 * the five planes that follow the visibility block header.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Plane Plane;

extern char *DISPLAY_GetVisibilityPlanes__Fv(void);
extern void ClipRayByPlanes__FPfT0PC4VEC3T2ffPC5Planei(float *tmin, float *tmax, const VEC3 *origin,
    const VEC3 *dir, float a, float b, const Plane *planes, int count);

void DISPLAY_ClipRayByFrustum__FPfT0PC4VEC3T2ff(float *tmin, float *tmax, const VEC3 *origin,
    const VEC3 *dir, float a, float b)
{
    char *planes;

    planes = DISPLAY_GetVisibilityPlanes__Fv();
    ClipRayByPlanes__FPfT0PC4VEC3T2ffPC5Planei(tmin, tmax, origin, dir, a, b,
        (const Plane *)(planes + 0x60), 5);
}
