/* OperaAlienLarge_Term__FP4Moby -- 148 bytes. LEVEL18.REL 0x0C59E8 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x3E; 8 of 37 words differ.
 * The hook calls are the same and run in the same order. Retail keeps the
 * node's class pointer in v1 for both calls, loads the first hook into v0
 * and the second into a2. The compiled code keeps the class pointer in v0
 * and loads both hooks into v1. This is a register allocation mismatch in
 * both hook calls.
 *
 * Terminates the state machine, then drains the child list by running two
 * hook functions per child (a terminate hook and an update hook) with their
 * adjusted part pointers, and finally calls the shared moby termination.
 *
 * Reopen with the class pointer loaded once into a local and reused for
 * both hooks, or each hook fetched into a local function pointer before the
 * call, which the sibling variants tried only partially.
 */
struct Moby;
struct StateMachine;

struct MobyNodeClass {
    char pad_00[0x10];
    short adjust10;                                   /* 0x10 */
    char pad_12[0x14 - 0x12];
    void (*update14)(void *part, void *moby);         /* 0x14 */
    char pad_18[0x20 - 0x18];
    short adjust20;                                   /* 0x20 */
    char pad_22[0x24 - 0x22];
    void (*term24)(void *part, void *moby);           /* 0x24 */
};

struct MobyNode {
    char pad_00[0x08];
    struct MobyNodeClass *cls;                        /* 0x08 */
};

struct OperaAlienData {
    char pad_00[0x38];
    char stateMachine38[0x4C - 0x38];                /* 0x38: StateMachine */
    struct MobyNode *node4C;                          /* 0x4C */
};

struct Moby {
    char pad_00[0x58];
    struct OperaAlienData *data58;                    /* 0x58 */
};

extern void Terminate__12StateMachine(void *machine);
extern void OperaShared_TerminateMoby__FP4Moby(struct Moby *self);

void OperaAlienLarge_Term__FP4Moby(struct Moby *self)
{
    struct OperaAlienData *d = self->data58;
    struct MobyNode **head;

    Terminate__12StateMachine(d->stateMachine38);
    head = &d->node4C;
    while (*head != 0) {
        struct MobyNode *node = *head;
        char *part = (char *)node + node->cls->adjust20;
        node->cls->term24(part, self);
        node->cls->update14((char *)node + node->cls->adjust10, self);
    }
    OperaShared_TerminateMoby__FP4Moby(self);
}
