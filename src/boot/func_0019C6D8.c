/* func_0019C6D8 -- 168 bytes.
 *
 * Calls every function that is registered for a reset of the I/O processor, in
 * the table of the system or in that of the user, each with its argument and its
 * own global pointer. The retail code also reads the global pointer before each
 * call and at the end, without using the value.
 *
 * Ported from OpenRAC/rac4-decomp, src/core/0012ED80.c (GPL-3.0).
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

/* Reads the global pointer, which C cannot name. */
static __inline__ void *EeGetGp(void)
{
    void *r;

    __asm__ __volatile__("move %0,$28" : "=r"(r));
    return r;
}

/* Sets the global pointer and returns its old value; C cannot name the register. */
static __inline__ void *EeSwapGp(void *p)
{
    void *old;

    __asm__ __volatile__("move %0,$28\n\tmove $28,%1" : "=&r"(old) : "r"(p) : "memory");
    return old;
}

void func_0019C6D8(int system, int event)
{
    ResetHandler *table;
    int count;
    void *savedGp;

    if (system) {
        table = D_002958C8;
        count = 32;
    } else {
        table = D_001D1180;
        count = D_001D1184;
    }
    savedGp = EeGetGp();
    if (count > 0) {
        ResetHandler *handler = table;
        int left = count;

        do {
            if (handler->function) {
                EeSwapGp(handler->gp);
                handler->function(event, handler->argument);
            }
            handler++;
        } while (--left != 0);
    }
    EeSwapGp(savedGp);
}
