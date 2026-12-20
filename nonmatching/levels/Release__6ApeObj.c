/* Release__6ApeObj -- 128 bytes. FE.REL 0x0B5640 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x4; 4 of 32 words differ.
 * The loop body matches. The prologue stores the two saved registers in the
 * opposite order from retail and places the return address store at a
 * different point, which also shifts the register copy of the argument.
 * This is prologue scheduling and register numbering.
 *
 * Releases each child object in the list at offset 0xFC by calling
 * descriptor hooks on the parent and on the child, then runs the base
 * object's release for this object.
 *
 * Reopen with the loop pointers declared or first assigned in the other
 * order, or with the next-child fetch moved relative to the hook calls,
 * since saved-register numbering follows first use in the function.
 */
typedef struct ApeObjDesc {
    char pad_00[0x10];
    short off10;                    /* 0x10 */
    char pad_12[2];
    void (*fn14)(void *self);       /* 0x14 */
    char pad_18[0x18];
    short off30;                    /* 0x30 */
    char pad_32[2];
    void (*fn34)(void *self, void *child);  /* 0x34 */
} ApeObjDesc;

typedef struct ApeObj {
    char pad_00[0x0C];
    ApeObjDesc *desc;               /* 0x0C */
    char pad_10[0xF8 - 0x10];
    struct ApeObj *next;            /* 0xF8 */
    struct ApeObj *child;           /* 0xFC */
} ApeObj;

extern void Release__10ApeBaseObj(void *self);

void Release__6ApeObj(ApeObj *self)
{
    ApeObj *c;
    ApeObj *n;

    n = self->child;
    if (n) {
        c = n;
        do {
            n = n->next;
            self->desc->fn34((char *)self + self->desc->off30, c);
            c->desc->fn14((char *)c + c->desc->off10);
            c = n;
        } while (n != 0);
    }
    Release__10ApeBaseObj(self);
}
