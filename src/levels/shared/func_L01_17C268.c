/* func_L01_17C268 -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the movement delta from the previous position, copies it into the
 * difference and scaled-difference records, and stores the horizontal distance.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_01_03EEE0.c.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x30];
    Vec3 position;              /* 0x30 */
    char pad3c[0x168 - 0x3C];
    float horizontal_distance;  /* 0x168 */
    char pad16C[4];
    Vec3 previous_pos;          /* 0x170 */
    char pad17C[4];
    Vec3 difference;            /* 0x180 */
    char pad18C[4];
    Vec3 scaled_difference;     /* 0x190 */
} Body;

extern float sqrtf(float);

static __inline__ void Sub3(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Copy3(Vec3 *out, Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void func_L01_17C268(Body *body)
{
    Vec3 delta;

    Sub3(&delta, &body->position, &body->previous_pos);
    Copy3(&body->difference, &delta);
    Copy3(&body->scaled_difference, &delta);
    body->horizontal_distance = sqrtf(delta.x * delta.x + delta.z * delta.z);
}
