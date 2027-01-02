/* Virtual tables of the classes. */

typedef struct {
    s16 delta;
    s16 index;
    void *function;
} VirtualEntry;
