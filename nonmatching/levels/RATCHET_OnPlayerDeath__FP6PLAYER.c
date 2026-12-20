/* RATCHET_OnPlayerDeath__FP6PLAYER -- 124 bytes. LEVEL3.REL 0x10BAA0 (5 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x2E; 8 of 31 words differ.
 * Control flow and call sequence match. The compiler keeps the node's
 * vtable pointer in one scratch register and the hook function pointer in
 * another, while retail swaps those two (and uses a different argument
 * register for the second hook pointer). This is a register allocation
 * mismatch affecting a handful of instructions.
 *
 * Drains the player's pending node list: for each head node it calls two
 * virtual hooks, passing the player's secondary object, and repeats while
 * the list head is still non-empty.
 *
 * Reopen with the node's vtable re-read for each hook call, as in retail,
 * and with each hook's function pointer copied into a local right before
 * its call, since the swapped v0/v1 assignment depends on which pointer is
 * live across the adjust load.
 */
struct PlayerNodeVtbl {
    char pad_00[0x10];
    short adjust10;                                 /* 0x10 */
    short pad_12;
    void (*hook14)(void *self, void *arg);          /* 0x14 */
    char pad_18[0x20 - 0x18];
    short adjust20;                                 /* 0x20 */
    short pad_22;
    void (*hook24)(void *self, void *arg);          /* 0x24 */
};

struct PlayerNode {
    char pad_00[0x8];
    struct PlayerNodeVtbl *vtbl;                    /* 0x8 */
};

struct PLAYER {
    char pad_000[0x260];
    void *secondary;                                /* 0x260 */
    char pad_264[0x570 - 0x264];
    struct PlayerNode *nodes;                       /* 0x570 */
};

void RATCHET_OnPlayerDeath__FP6PLAYER(struct PLAYER *self)
{
    struct PlayerNode **head;
    void *arg;

    head = &self->nodes;
    arg = self->secondary;
    if (*head != 0) {
        do {
            struct PlayerNode *node = *head;

            node->vtbl->hook24((char *)node + node->vtbl->adjust20, arg);
            node->vtbl->hook14((char *)node + node->vtbl->adjust10, arg);
        } while (*head != 0);
    }
}
