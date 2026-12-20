/* OperaAlienMedium_Term__FP4Moby -- 148 bytes. LEVEL18.REL 0x0C6750 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x3E; 7 of 37 words differ.
 * The hook calls are the same and run in the same order. Retail keeps the
 * child's info pointer in v1 for both hooks, loads the first hook into v0
 * and the second into a2. The compiled code loads the info pointer into v0
 * and then overwrites that register with the hook, so both hook calls go
 * through v0. This is a register allocation mismatch in both hook calls.
 *
 * Terminates the state machine, drains the child list at the data block by
 * invoking each child's two hooks with adjusted part pointers, then
 * terminates the moby through the shared routine.
 *
 * Reopen by loading the info pointer once and reusing it for both hooks,
 * dropping the reload between the two calls, since the compiled code
 * reloads it into the register it then overwrites with the hook. The Large
 * sibling already avoided the locals and still mismatched, so the local
 * layout alone is not the lever.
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

void OperaAlienMedium_Term__FP4Moby(struct OperaMoby *self)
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
