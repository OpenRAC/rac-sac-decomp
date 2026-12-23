/* DISPLAY_IsShellVisible__FPC4VEC3ff -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests two concentric spheres against the five visibility planes. Returns 0
 * when the outer one is hidden, else 2, with bit 0 set as well while the inner
 * one is on the visible side of every plane.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Plane {
    float x, y, z, w;
} Plane;

typedef struct VisibilityPlanes {
    char pad_00[0x60];
    Plane plane[5];                 /* 0x60 */
} VisibilityPlanes;

extern VisibilityPlanes *DISPLAY_GetVisibilityPlanes__Fv(void);

int DISPLAY_IsShellVisible__FPC4VEC3ff(const VEC3 *center, float inner, float outer)
{
    int visible = 3;
    float x = center->x;
    float y = center->y;
    float z = center->z;
    float innerLimit = -inner;
    float outerLimit = -outer;
    VisibilityPlanes *planes = DISPLAY_GetVisibilityPlanes__Fv();
    const Plane *plane = planes->plane;
    const Plane *end = planes->plane + 5;

    do {
        float distance = x * plane->x + y * plane->y + z * plane->z + plane->w;

        if (distance < outerLimit) {
            return 0;
        }
        if (distance < innerLimit) {
            visible &= ~1;
        }
        plane++;
    } while (plane != end);
    return visible;
}
