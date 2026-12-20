/* SpiderBot_GetExtraContentSize__Fv -- 88 bytes. LEVEL29.REL 0x10D8D0 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x10; 2 of 22 words differ.
 * Everything matches except the order of the first two descriptor stores:
 * retail writes the first field before the third, while the compiled code
 * writes them the other way around despite the source order. This is
 * scheduling.
 *
 * Fills a six-word descriptor on the stack, calls the transient data size
 * routine, then stores the four-byte-aligned sum of the first descriptor
 * field and the returned size in a module word and returns it.
 *
 * Reopen with the descriptor assignments written in the order zero, two,
 * five, one, three, four, which is the order retail stores them in, to see
 * whether the first two stores fall in retail's order.
 */
extern int GetTransientDataExtraSize__12StateMachine(void);
extern int D_L29_0027F6E8;

int SpiderBot_GetExtraContentSize__Fv(void)
{
    int desc[6];
    int extra;
    int total;

    desc[0] = 0x1C;
    desc[5] = 0xC;
    desc[2] = 0x1C;
    desc[1] = 0;
    desc[3] = 0;
    desc[4] = 0;
    extra = GetTransientDataExtraSize__12StateMachine();
    total = (desc[0] + extra + 3) & -4;
    D_L29_0027F6E8 = total;
    return total;
}
