/* func_00148B28 -- 372 bytes.
 *
 * A function of the boot executable at 0x00148B28; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gathers the 48 counters of an object: a first pass without counters clears
 * the visited mark, a second pass fills them. Copies the counters and stores
 * the sum func_00149528 computes for two masks, each only where the caller asks.
 * Returns the first error, otherwise 0. The original also tests the result of
 * a pass where it is always 0.
 */

typedef struct Counters {
    int values[48];
} Counters;
typedef struct Object {
    char pad_00[0x28];
    int visited; /* 0x28 */
} Object;

extern Counters *func_00149470(Counters *counters);
extern int func_00149528(Counters *counters, unsigned int mask, unsigned int event_mask);
extern int func_00148CA0(Object *self, Counters *counters);

static __inline__ int Gather(Object *self, Counters *counters)
{
    int result;
    if (counters) {
        if (!self->visited) {
            result = func_00148CA0(self, counters);
            if (result) return result;
            self->visited = 1;
        }
    } else {
        result = func_00148CA0(self, 0);
        if (result) return result;
        self->visited = 0;
    }
    return 0;
}

int func_00148B28(Object *self, unsigned int mask, unsigned int event_mask, int *total, Counters *out)
{
    Counters counters;
    int result;
    if (total) *total = 0;
    func_00149470(&counters);
    result = Gather(self, 0);
    if (result) return result;
    result = Gather(self, &counters);
    if (result) return result;
    if (out) *out = counters;
    if (total) *total = func_00149528(&counters, mask, event_mask);
    return 0;
}
