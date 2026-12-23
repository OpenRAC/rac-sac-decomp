/* VEC_BBoxToBSphere__FP4VEC3T0P4VEC4 -- 392 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the sphere around a bounding box: its center is the middle of the box
 * and its radius the distance to the farthest corner.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

extern float VEC_Length__FP4VEC3(VEC3 *v);

static __inline__ void Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void VEC_BBoxToBSphere__FP4VEC3T0P4VEC4(VEC3 *min, VEC3 *max, VEC4 *sphere)
{
    VEC3 corners[8];
    VEC3 delta;
    float radius = 0.0f;
    unsigned int i;

    sphere->x = (max->x + min->x) * 0.5f;
    sphere->y = (max->y + min->y) * 0.5f;
    sphere->z = (max->z + min->z) * 0.5f;
    Set(&corners[0], min->x, min->y, min->z);
    Set(&corners[1], min->x, min->y, max->z);
    Set(&corners[2], min->x, max->y, min->z);
    Set(&corners[3], min->x, max->y, max->z);
    Set(&corners[4], max->x, min->y, min->z);
    Set(&corners[5], max->x, min->y, max->z);
    Set(&corners[6], max->x, max->y, min->z);
    Set(&corners[7], max->x, max->y, max->z);
    for (i = 0; i < 8; i++) {
        float length;

        delta.x = corners[i].x - sphere->x;
        delta.y = corners[i].y - sphere->y;
        delta.z = corners[i].z - sphere->z;
        length = VEC_Length__FP4VEC3(&delta);
        if (length > radius) {
            radius = length;
        }
    }
    sphere->w = radius;
}
