/* IntersectRayWithNormalOBB2D__FPfPC4VEC2T1fT1PC7MATRIX4 -- 732 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clips a ray on the ground plane against an oriented box; returns 0 on a miss, else the
 * number of the side the ray enters through (5 when it starts inside) and the distance.
 * The retail code clears the turned direction before it fills it in and copies it twice;
 * the temporary value and the parameter passed by value stand for this.
 */

typedef struct VEC2 { float x, y; } VEC2;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

static __inline__ void Assign(VEC2 *out, VEC2 v)
{
    *out = v;
}

static __inline__ void Set(VEC2 *v, float x, float y)
{
    v->x = x;
    v->y = y;
}

int IntersectRayWithNormalOBB2D__FPfPC4VEC2T1fT1PC7MATRIX4(float *out, const VEC2 *origin, const VEC2 *direction,
    float limit, const VEC2 *extent, const MATRIX4 *matrix)
{
    float enter, leave;
    int side;
    VEC2 local;

    Assign(&local, (VEC2){
        direction->x * matrix->row[0].x + direction->y * matrix->row[0].z,
        direction->x * matrix->row[2].x + direction->y * matrix->row[2].z
    });
    {
        VEC2 delta;

        Set(&delta, matrix->row[3].x - origin->x, matrix->row[3].z - origin->y);
        enter = 0.0f;
        leave = limit;
        side = 5;
        {
            float speed = local.x;
            float distance = delta.x * matrix->row[0].x + delta.y * matrix->row[0].z;
            float low = distance - extent->x;
            float high = distance + extent->x;

            if (speed > 0.0f) {
                if (speed * leave < low)
                    return 0;
                if (speed * enter < low) {
                    enter = low / speed;
                    side = 1;
                }
                if (high < speed * enter)
                    return 0;
                if (high < speed * leave)
                    leave = high / speed;
            } else {
                if (speed * enter < low)
                    return 0;
                if (speed * leave < low)
                    leave = low / speed;
                if (high < speed * leave)
                    return 0;
                if (high < speed * enter) {
                    enter = high / speed;
                    side = 2;
                }
            }
        }
        {
            float speed = local.y;
            float distance = delta.x * matrix->row[2].x + delta.y * matrix->row[2].z;
            float low = distance - extent->y;
            float high = distance + extent->y;

            if (speed > 0.0f) {
                if (speed * leave < low)
                    return 0;
                if (speed * enter < low) {
                    enter = low / speed;
                    side = 3;
                }
                if (high < speed * enter)
                    return 0;
            } else {
                if (speed * enter < low)
                    return 0;
                if (speed * leave < low)
                    leave = low / speed;
                if (high < speed * leave)
                    return 0;
                if (high < speed * enter) {
                    enter = high / speed;
                    side = 4;
                }
            }
        }
    }
    *out = enter;
    return side;
}
