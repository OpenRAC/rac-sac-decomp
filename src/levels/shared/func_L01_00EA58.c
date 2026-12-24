/* func_L01_00EA58 -- 392 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places the camera's eye and focus for a view direction: the eye is set back
 * from its source point, and the focus is raised along the camera's up axis and
 * moved sideways, at a right angle to the direction.
 */

typedef struct VEC3 {
    float x;                        /* 0x0 */
    float y;                        /* 0x4 */
    float z;                        /* 0x8 */
} VEC3;

typedef struct CameraBasis {
    VEC3 forward;                   /* 0x00 */
    VEC3 up;                        /* 0x0C */
    VEC3 side;                      /* 0x18 */
} CameraBasis;

typedef struct CameraDriver {
    char pad_000[0x54];
    CameraBasis basis;              /* 0x054 */
    char pad_078[0x20C];
    float raise;                    /* 0x284 */
    float side;                     /* 0x288 */
} CameraDriver;

extern CameraDriver D_L01_002D5BA0;
extern float sqrtf(float x);
extern void func_L01_00E9F0(VEC3 *out, const VEC3 *source, const VEC3 *direction, float distance);

void func_L01_00EA58(VEC3 *focus, VEC3 *eye, const VEC3 *base, const VEC3 *source, const VEC3 *direction, float distance)
{
    const CameraBasis *basis;
    const VEC3 *up;
    VEC3 left;
    float inverse;
    float raise;
    float side;
    float length;

    func_L01_00E9F0(eye, source, direction, distance);
    basis = &D_L01_002D5BA0.basis;
    up = &basis->up;
    left.x = up->y * direction->z - up->z * direction->y;
    left.y = up->z * direction->x - up->x * direction->z;
    left.z = up->x * direction->y - up->y * direction->x;
    length = sqrtf(left.x * left.x + left.y * left.y + left.z * left.z);
    inverse = 1.0f / length;
    left.x = inverse * left.x;
    left.y = inverse * left.y;
    left.z = inverse * left.z;
    raise = D_L01_002D5BA0.raise;
    focus->x = base->x + up->x * raise;
    focus->y = base->y + up->y * raise;
    focus->z = base->z + up->z * raise;
    side = D_L01_002D5BA0.side;
    focus->x += left.x * side;
    focus->y += left.y * side;
    focus->z += left.z * side;
}
