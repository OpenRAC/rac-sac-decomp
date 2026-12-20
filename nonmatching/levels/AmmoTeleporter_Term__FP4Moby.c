/* AmmoTeleporter_Term__FP4Moby -- 132 bytes. LEVEL1.REL 0x0BA378 (8 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x36; 8 of 33 words differ.
 * Control flow, stack frame and instruction sequence match retail. The
 * compiler holds the class-table pointer in v0 and the first hook target in
 * v1, while retail uses v1 for the table pointer and v0 for the first hook.
 * Retail also keeps the second hook target in a2, where the compiled code
 * uses v1. This is purely a register allocation mismatch.
 *
 * Tears down the teleporter's list of attached objects: while the list head
 * stored in the teleporter's data block is non-empty, it calls two teardown
 * hooks of the head object's class table, each with the object adjusted by
 * a table offset and the teleporter as argument.
 *
 * Reopen with a form that changes the live ranges of the table pointer and
 * the two hook pointers, for example caching the class table in a local per
 * call or calling through a typed function pointer local, so that the
 * second hook target can be held in a2 instead of v1.
 */
struct TpVT {
    char pad_00[0x10];
    short off10;                        /* 0x10 */
    char pad_12[0x14 - 0x12];
    void (*hook14)(void *obj, void *moby);   /* 0x14 */
    char pad_18[0x20 - 0x18];
    short off20;                        /* 0x20 */
    char pad_22[0x24 - 0x22];
    void (*hook24)(void *obj, void *moby);   /* 0x24 */
};

struct TpObj {
    char pad_00[8];
    struct TpVT *vt;                    /* 0x08 */
};

struct TpData {
    struct TpObj *head;                 /* 0x00 */
};

struct TpMoby {
    char pad_00[0x58];
    struct TpData *data;                /* 0x58 */
};

void AmmoTeleporter_Term__FP4Moby(struct TpMoby *self)
{
    struct TpData *t = self->data;
    struct TpObj **link = &t->head;
    struct TpObj *obj;

    if (*link != 0) {
        do {
            obj = *link;
            obj->vt->hook24((char *)obj + obj->vt->off20, self);
            obj->vt->hook14((char *)obj + obj->vt->off10, self);
        } while (*link != 0);
    }
}
