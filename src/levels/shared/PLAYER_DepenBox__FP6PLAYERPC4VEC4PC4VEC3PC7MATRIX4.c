/* PLAYER_DepenBox__FP6PLAYERPC4VEC4PC4VEC3PC7MATRIX4 -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the position of an object raised by 0.75 and pushes a sphere of
 * radius 0.4 at that point out of an oriented box given by its center, half
 * sizes and three axes.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/18_multiplayer_03/LEVEL_18_0485C8.c.
 */

typedef struct {
    float x, y, z;
    float w;
} Vec4;

typedef struct {
    char pad00[0x30];
    Vec4 pos;
    char pad40[0x2C8 - 0x40];
    Vec4 acc;
} Obj;

extern int DepenetrateSphereFromUniformOBB__FP4VEC3fPC4VEC3N42f(Vec4 *p, float radius, const Vec4 *center, const Vec4 *half, const Vec4 *axis_x, const Vec4 *axis_y, const Vec4 *axis_z, float scale_squared);

static __inline__ void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddTo(Vec4 *out, const Vec4 *a)
{
    out->x += a->x;
    out->y += a->y;
    out->z += a->z;
}

static __inline__ float Dot(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

void PLAYER_DepenBox__FP6PLAYERPC4VEC4PC4VEC3PC7MATRIX4(Obj *o, const Vec4 *center, const Vec4 *half, const Vec4 *axis)
{
    Vec4 point[2];
    Vec4 push;
    unsigned char touched;

    Copy(&point[0], &o->pos);
    point[0].y += 0.75f;
    Copy(&point[1], &point[0]);
    touched = DepenetrateSphereFromUniformOBB__FP4VEC3fPC4VEC3N42f(&point[0], 0.4f, center, half, &axis[0], &axis[1], &axis[2], Dot(axis, axis));
    if (touched) {
        Subtract(&push, &point[0], &point[1]);
        AddTo(&o->acc, &push);
    }
}
