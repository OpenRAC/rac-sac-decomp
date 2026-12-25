/* GetAABBFromParabola__FP4VEC3T0PC4VEC3T2fff -- 420 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the box around a sphere that flies along a parabola: it starts with
 * the box at the start point and adds the sphere at the turning point, when that
 * is reached in time, and at the end point.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

extern void MergeAABBWithSphere__FP4VEC3T0PC4VEC3f(VEC3 *min, VEC3 *max, const VEC3 *center, float radius);

void GetAABBFromParabola__FP4VEC3T0PC4VEC3T2fff(VEC3 *min, VEC3 *max, const VEC3 *pos, const VEC3 *velocity,
                                                float gravity, float radius, float time)
{
    VEC3 point;
    float px = pos->x;
    float py = pos->y;
    float pz = pos->z;
    float vx = velocity->x;
    float vy = velocity->y;
    float vz = velocity->z;
    float turn = -(vy * gravity) / (gravity * gravity);

    min->x = pos->x - radius;
    min->y = pos->y - radius;
    min->z = pos->z - radius;
    max->x = pos->x + radius;
    max->y = pos->y + radius;
    max->z = pos->z + radius;
    if (turn > 0.0f && turn < time) {
        point.x = px + vx * turn;
        point.y = py + vy * turn + gravity * (turn * 0.5f * turn);
        point.z = pz + vz * turn;
        MergeAABBWithSphere__FP4VEC3T0PC4VEC3f(min, max, &point, radius);
    }
    point.x = px + vx * time;
    point.y = py + vy * time + gravity * (time * 0.5f * time);
    point.z = pz + vz * time;
    MergeAABBWithSphere__FP4VEC3T0PC4VEC3f(min, max, &point, radius);
}
