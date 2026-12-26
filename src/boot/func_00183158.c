/* func_00183158 -- 84 bytes.
 *
 * Runs the function for the power button with its argument and with the global
 * pointer that was saved with it, unless the library is busy with it.
 *
 * Ported from OpenRAC/rac4-decomp, src/core/00137178.c (GPL-3.0).
 */

typedef void (*PowerCallback)(void *argument);

extern int D_001CDA64;
extern PowerCallback D_0028EC08;
extern void *D_0028EC0C;
extern void *D_0028EC10;

/* Sets the global pointer, which C cannot name. */
static __inline__ void EeSetGp(void *p)
{
    __asm__ __volatile__("move $28,%0" : : "r"(p) : "memory");
}

/* Loads the global pointer from memory and returns its old value; C cannot name the register. */
static __inline__ void *EeSwapInGp(void **p)
{
    void *old;

    __asm__ __volatile__("move %0,$28\n\tlw $28,%1" : "=&r"(old) : "m"(*p));
    return old;
}

void func_00183158(void)
{
    PowerCallback callback = D_0028EC08;

    if (callback && D_001CDA64 == 0) {
        void *savedGp = EeSwapInGp(&D_0028EC0C);

        callback(D_0028EC10);
        EeSetGp(savedGp);
    }
}
