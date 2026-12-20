/* CrateTeleporter_Term__FP4Moby -- 132 bytes. LEVEL1.REL 0x12E4D0 (18 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x36; 8 of 33 words differ.
 * Register allocation differs in both hook calls. In the first, the class
 * pointer and the hook pointer take each other's temporaries relative to
 * retail. In the second, the class temporary matches the first call's swap,
 * but the hook goes into an argument register rather than a temporary.
 * Register allocation only, no reordering.
 *
 * Tears down the teleporter's linked list of attached objects: while the
 * list head is non-empty, runs each object through its class's two teardown
 * hooks.
 *
 * Reopen with the plain while form used in the sibling Term functions
 * (testing the list head directly rather than through a link pointer and
 * do/while), which already matches the first hook call there.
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
    char pad_00[0x18];
    struct TpObj *head;                 /* 0x18 */
};

struct TpMoby {
    char pad_00[0x58];
    struct TpData *data;                /* 0x58 */
};

void CrateTeleporter_Term__FP4Moby(struct TpMoby *self)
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
