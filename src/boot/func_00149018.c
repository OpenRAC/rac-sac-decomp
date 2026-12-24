/* func_00149018 -- 128 bytes.
 *
 * A function of the boot executable at 0x00149018; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes the counters to the method in entry 1 of the object's method table.
 * With counters this is done only when the visited mark is clear, and sets it;
 * without counters it clears the mark. Returns the error of the call,
 * otherwise 0.
 */

typedef struct Object Object;
typedef struct Method {
    short delta;
    short index;
    int (*call)(void *self, int *counters);
} Method;
struct Object {
    int visited;
    char pad_04[0x4C];
    Method *methods; /* 0x50 */
};

int func_00149018(Object *self, int *counters)
{
    int result;
    if (counters) {
        if (!self->visited) {
            result = self->methods[1].call((char *)self + self->methods[1].delta, counters);
            if (result) return result;
            self->visited = 1;
        }
    } else {
        result = self->methods[1].call((char *)self + self->methods[1].delta, 0);
        if (result) return result;
        self->visited = 0;
    }
    return 0;
}
