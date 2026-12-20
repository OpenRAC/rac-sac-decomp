/* OperaAlienSmall_Term__FP4Moby -- 148 bytes. LEVEL18.REL 0x0C7138 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x3E; 7 of 37 words differ.
 * Control flow, frame, loop shape and calls all match retail. Inside the
 * loop, the attempt keeps the child's info pointer in v0 where retail uses
 * v1, and for the second hook call retail puts the function pointer in a2
 * while the attempt reuses v0. This is a register allocation mismatch
 * confined to the two hook calls.
 *
 * Termination hook for an opera-style object: terminates the embedded state
 * machine, then drains the child list by calling each child's two hooks
 * (each adjusted by a per-child offset) until the list is empty, and
 * finally calls the shared moby-termination routine.
 *
 * Reopen with the two hook calls written through separate function-pointer
 * locals, one per hook, with the child's info word re-read before each call
 * as retail does. The reused-local form has so far placed both pointers in
 * the same register, while retail uses one register for the first pointer
 * and a2 for the second.
 */
extern void Terminate__12StateMachine(void *sm);
extern void OperaShared_TerminateMoby__FP4Moby(void *moby);

struct OperaElemInfo {
    char pad_00[0x10];
    short adjust10;                       /* 0x10 */
    char pad_12[0x14 - 0x12];
    void (*fn14)(void *self, void *moby); /* 0x14 */
    char pad_18[0x20 - 0x18];
    short adjust20;                       /* 0x20 */
    char pad_22[0x24 - 0x22];
    void (*fn24)(void *self, void *moby); /* 0x24 */
};

struct OperaElem {
    char pad_00[0x08];
    struct OperaElemInfo *info;           /* 0x08 */
};

struct OperaData {
    char pad_00[0x38];
    char sm[0x4C - 0x38];                 /* 0x38 state machine */
    struct OperaElem *list;               /* 0x4C */
};

struct OperaMoby {
    char pad_00[0x58];
    struct OperaData *data;               /* 0x58 */
};

void OperaAlienSmall_Term__FP4Moby(struct OperaMoby *self)
{
    struct OperaData *d = self->data;
    struct OperaElem **listp = &d->list;
    struct OperaElem *e;
    struct OperaElemInfo *info;
    void (*fn)(void *self, void *moby);

    Terminate__12StateMachine(d->sm);
    while (*listp != 0) {
        e = *listp;
        info = e->info;
        fn = info->fn24;
        fn((char *)e + info->adjust20, self);
        info = e->info;
        fn = info->fn14;
        fn((char *)e + info->adjust10, self);
    }
    OperaShared_TerminateMoby__FP4Moby(self);
}
