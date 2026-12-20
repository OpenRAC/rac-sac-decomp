/* PAR_ClearGroup__FP9PAR_Group -- 312 bytes. LEVEL1.REL 0x060320 (30 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0xC8; 4 of 78 words differ.
 * Everything matches until the kind-0 path, where the attempt loads the
 * node's buffer pointer for the memset call before setting the size
 * constant and doing the pool stores, while retail loads it in the call's
 * delay slot after the pool store. The pool store's relocation therefore
 * also lands in a different slot. Instruction scheduling mismatch.
 *
 * Detaches a particle group's list head from its ring and then drains the
 * entries back into per-kind pools: kind 0 pushes onto a free stack and
 * clears a 0x1000-byte buffer, kinds 1 and 2 call pool-release helpers.
 *
 * Reopen with the buffer pointer field typed differently (for example as a
 * data or void pointer rather than the same node struct type) or the memset
 * argument read from a separately named member, since the compiler is
 * probably hoisting the load because it sees no alias with the global
 * store, whereas retail apparently treats them as potentially aliasing.
 */
struct ParNode {
    struct ParNode *p0;     /* 0x00 */
    struct ParNode *p4;     /* 0x04 */
    struct ParNode *p8;     /* 0x08 */
    struct ParNode *pC;     /* 0x0C */
    char pad_10[2];
    unsigned char kind;     /* 0x12 */
};

extern struct ParNode *D_L01_003223D0;
extern char D_L01_003223DC[];
extern char D_L01_003223F0[];

extern void *memset(void *dst, int c, unsigned int n);
extern void func_L01_07CDA8(char *pool, struct ParNode *n);
extern void func_L01_07CF88(char *pool, struct ParNode *n);

void PAR_ClearGroup__FP9PAR_Group(struct ParNode *h)
{
    struct ParNode *n;
    unsigned char kind;

    if (h->p4 == h)
        return;
    h->p8->pC = h->pC;
    h->pC->p8 = h->p8;
    h->p8 = h;
    h->pC = h;
    kind = h->kind;
    while (h->p4 != h) {
        n = h->p4;
        n->p0->p4 = n->p4;
        n->p4->p0 = n->p0;
        switch (kind) {
        case 0:
            n->p4 = D_L01_003223D0;
            D_L01_003223D0 = n;
            memset(n->p8, 0, 0x1000);
            break;
        case 1:
            func_L01_07CDA8(D_L01_003223DC, n);
            break;
        case 2:
            func_L01_07CF88(D_L01_003223F0, n);
            break;
        }
    }
}
