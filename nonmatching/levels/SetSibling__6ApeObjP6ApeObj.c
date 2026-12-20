/* SetSibling__6ApeObjP6ApeObj -- 96 bytes. FE.REL 0x0B5F50 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0xC; 8 of 24 words differ.
 * Retail copies the new sibling argument into a saved register before the
 * return address is spilled and keeps the old sibling directly in the
 * second argument register, leaving a nop in the branch delay slot. The
 * compiled code spills first, keeps the old sibling in a third argument
 * register that is later copied into the second, and fills the delay slot
 * with the sibling copy. This is an argument register allocation and
 * scheduling mismatch that shifts most of the first half of the function.
 *
 * Replaces an object's next-sibling link: the old sibling is notified
 * through its virtual handler (adjusting the this pointer by the vtable's
 * stored offset), the new sibling is stored, and its reference count is
 * incremented if it is non-null.
 *
 * Reopen with the virtual call written without the local old pointer
 * (reading the link field directly for both the receiver and the second
 * argument), so the old sibling has a single use pattern and may be
 * assigned to the second argument register as retail does.
 */
struct ApeObj;

struct ApeObjVtbl {
    char pad_00[0x10];
    short delta;                                       /* 0x10 */
    void (*handler)(void *self, struct ApeObj *child); /* 0x14 */
};

struct ApeObj {
    unsigned short refs;                               /* 0x00 */
    char pad_02[0xA];
    struct ApeObjVtbl *vptr;                           /* 0x0C */
    char pad_10[0xF8 - 0x10];
    struct ApeObj *nextSibling;                        /* 0xF8 */
    struct ApeObj *firstChild;                         /* 0xFC */
};

void SetSibling__6ApeObjP6ApeObj(struct ApeObj *self, struct ApeObj *sibling)
{
    struct ApeObj *old = self->nextSibling;

    if (old != 0) {
        old->vptr->handler((char *)old + old->vptr->delta, old);
    }
    self->nextSibling = sibling;
    if (sibling != 0) {
        sibling->refs++;
    }
}
