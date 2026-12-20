/* OperaLemur_Term__FP4Moby -- 148 bytes. LEVEL18.REL 0x0CE850 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x3E; 7 of 37 words differ.
 * Structure, frame and calls match retail. The only differences are in the
 * hook calls inside the loop, where the info pointer lands in v0 instead of
 * v1 and the second hook's function pointer uses v0 instead of a2: a
 * register allocation mismatch.
 *
 * Termination hook for an opera-style object: terminates the embedded state
 * machine, calls both hooks of each child in the child list until it is
 * empty, and then calls the shared moby-termination routine.
 *
 * Reopen with separate locals for the first and second hook function
 * pointers (or direct nested calls) so the allocator is not forced to reuse
 * one register, since the same source shape has failed identically for
 * several sibling functions.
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

void OperaLemur_Term__FP4Moby(struct OperaMoby *self)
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
