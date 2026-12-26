/* func_0019C5C8 -- 184 bytes.
 *
 * Registers a function that is called when the I/O processor is reset, with its
 * argument and the global pointer that it needs. A number with the top bit set
 * goes into the table of the system, any other into that of the user. Returns 0,
 * or an error when the number is too large.
 *
 * Ported from OpenRAC/rac4-decomp, src/core/0012EC70.c (GPL-3.0).
 */

typedef struct ResetHandler {
    void (*function)(int event, void *argument);
    void *argument;
    void *gp;
    int unkC;
} ResetHandler;

extern ResetHandler *D_001D1180;        /* table of the user */
extern unsigned int D_001D1184;
extern ResetHandler D_002958C8[32];     /* table of the system */
extern int func_0019A4F0(void);
extern int func_0019A540(void);

/* Reads the global pointer, which C cannot name. */
static __inline__ void *EeGetGp(void)
{
    void *r;

    __asm__ __volatile__("move %0,$28" : "=r"(r));
    return r;
}

int func_0019C5C8(int id, void (*function)(int, void *), void *argument)
{
    ResetHandler *table;
    unsigned int count;
    int enabled;

    if (id < 0) {
        table = D_002958C8;
        id &= 0x7FFFFFFF;
        count = 32;
    } else {
        table = D_001D1180;
        count = D_001D1184;
    }
    if ((unsigned int)id >= count) return 0x80000069;
    enabled = func_0019A4F0();
    table[id].function = function;
    table[id].argument = argument;
    table[id].gp = EeGetGp();
    if (enabled) func_0019A540();
    return 0;
}
