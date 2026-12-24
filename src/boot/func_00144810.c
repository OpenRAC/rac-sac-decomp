/* func_00144810 -- 140 bytes.
 *
 * A function of the boot executable at 0x00144810; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives a channel a list of points and sets its flag 0x10. The first value of
 * the points has to go up from one to the next, and the second to lie between 0
 * and 1; the second value of the first point is not checked. Returns 37 for a
 * list that breaks this or a negative number of points, otherwise 0.
 */

typedef struct Point {
    float x;
    float y;
    float z;
} Point;
typedef struct Channel {
    char pad_00[0x78];
    unsigned int flags;
    char pad_7C[0x124];
    Point *points;
    int pointCount;
} Channel;

int func_00144810(Channel *self, Point *points, int count)
{
    if (count < 0) return 37;
    if (points) {
        int i;
        for (i = 1; i < count; i++) {
            if (points[i].x <= points[i - 1].x) return 37;
            if (points[i].y < 0.0f || points[i].y > 1.0f) return 37;
        }
    }
    self->points = points;
    self->pointCount = count;
    self->flags |= 0x10;
    return 0;
}
