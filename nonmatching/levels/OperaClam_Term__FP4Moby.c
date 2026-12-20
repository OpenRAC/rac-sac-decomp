/* OperaClam_Term__FP4Moby -- 148 bytes. LEVEL18.REL 0x0C9448 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x3E; 7 of 37 words differ.
 * Everything matches retail except register choice in the loop body: the
 * info pointer is held in v0 where retail uses v1, and the second hook's
 * function pointer is in v0 where retail uses a2. Register allocation
 * mismatch only; the frame, branches and calls are identical.
 *
 * Termination hook for an opera-style object: terminates the embedded state
 * machine, runs both hooks of every child in the child list until the list
 * is empty, then calls the shared moby-termination routine.
 *
 * Reopen with distinct function-pointer locals for the two hook calls, or
 * with the calls written as direct member-call expressions. Retail uses
 * different registers for the two pointers, and the single reused local has
 * so far placed both in the same register.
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

void OperaClam_Term__FP4Moby(struct OperaMoby *self)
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
