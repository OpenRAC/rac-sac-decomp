/* Dump__11ApeInstancei -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Dumps the base object, logs two instance fields, and when the depth is
 * positive and the instance has a skeleton, dumps the skeleton one level
 * shallower.
 */

typedef struct ApeInstanceVtable {
    char pad_00[0x38];
    short skeletonDelta;                    /* 0x38 */
    short pad_3A;                           /* 0x3A */
    void *(*getSkeleton)(void *self);       /* 0x3C */
} ApeInstanceVtable;

typedef struct ApeInstance {
    char pad_00[0xC];
    ApeInstanceVtable *vtable;              /* 0x0C */
    char pad_10[0x104];
    int field114;                           /* 0x114 */
    int field118;                           /* 0x118 */
} ApeInstance;

extern void Dump__6ApeObji(void *self, int depth);
extern void Dump__C11ApeSkeletoni(const void *skeleton, int depth);
extern void Printf__6ApeLogPCce(const char *fmt, ...);
extern char D_FE_00134C88[];
extern char D_FE_00134C98[];

void Dump__11ApeInstancei(ApeInstance *self, int depth)
{
    Dump__6ApeObji(self, depth);
    Printf__6ApeLogPCce(D_FE_00134C88, self->field114);
    Printf__6ApeLogPCce(D_FE_00134C98, self->field118);
    if (depth > 0) {
        if (self->vtable->getSkeleton((char *)self + self->vtable->skeletonDelta)) {
            Dump__C11ApeSkeletoni(
                self->vtable->getSkeleton((char *)self + self->vtable->skeletonDelta),
                depth - 1);
        }
    }
}
