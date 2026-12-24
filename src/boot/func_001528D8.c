/* func_001528D8 -- 128 bytes.
 *
 * A function of the boot executable at 0x001528D8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores a list of points and their number in the object. The first member
 * has to grow from point to point and the second one has to lie between 0
 * and 1, from the second point on; otherwise, or when the number is
 * negative, the result is 37.
 */

typedef struct Point {
    float x;
    float y;
    float z;
} Point;

typedef struct Object {
    char pad_00[0x78];
    Point *points;   /* 0x78 */
    int count;       /* 0x7C */
} Object;

int func_001528D8(Object *self, Point *points, int count)
{
    int i;

    if (count < 0) return 37;
    if (points) {
        for (i = 1; i < count; i++) {
            if (points[i].x <= points[i - 1].x || points[i].y < 0.0f || points[i].y > 1.0f) return 37;
        }
    }
    self->points = points;
    self->count = count;
    return 0;
}
