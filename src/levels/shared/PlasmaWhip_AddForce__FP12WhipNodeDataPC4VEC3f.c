/* PlasmaWhip_AddForce__FP12WhipNodeDataPC4VEC3f -- 308 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pulls a whip node toward a point: the velocity gains the offset to the
 * point, scaled by the given force.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct WhipNodeData {
    VEC3 pos;      /* 0x00 */
    VEC3 velocity; /* 0x0C */
} WhipNodeData;

extern float sqrtf(float x);

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

/* Normalizes v and returns its former length, 0 when it is too short. */
static __inline__ float Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;

    if (lengthSq < 9.5367432e-07f) {
        return 0.0f;
    }
    length = sqrtf(lengthSq);
    Scale(v, v, 1.0f / length);
    return length;
}

void PlasmaWhip_AddForce__FP12WhipNodeDataPC4VEC3f(WhipNodeData *node, const VEC3 *target, float force)
{
    VEC3 dir;
    float length;

    Sub(&dir, target, &node->pos);
    length = Normalize(&dir);
    AddScaled(&node->velocity, &dir, force * length);
}
