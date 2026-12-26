/* func_00182D28 -- 208 bytes.
 *
 * Thread of the disc library that runs the callbacks. Each turn waits for the
 * callback semaphore. When the library has handed over the function number -1,
 * the thread clears the state of the callback system, then ends and deletes
 * itself. Otherwise it calls the function set by the game, if there is one and a
 * command has ended, with the number of that command and with the global pointer
 * of the game.
 */

typedef void (*DiscCallback)(int command);

extern int D_001CDA50;                  /* above 0: print debug text */
extern volatile int D_001CDA54;         /* id of this thread */
extern volatile int D_001CDA60;         /* callback semaphore */
extern volatile int D_001CDA74;
extern volatile int D_001CDAA0;         /* function number, -1 to end */
extern volatile int D_001CDAA4;         /* command that has ended */
extern volatile DiscCallback D_0028EC00;
extern void *D_0028EC04;
extern volatile int D_0028EC14;
extern const char D_00204518[];
extern int func_00190BA0(void);
extern int func_00190DA0(int semaphore);
extern int func_00193810(const char *format, ...);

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

void func_00182D28(void)
{
    while (1) {
        DiscCallback callback;

        func_00190DA0(D_001CDA60);
        if (D_001CDAA0 == -1) {
            D_001CDA74 = 0;
            D_001CDAA0 = 0;
            D_001CDA54 = 0;
            D_0028EC14 = 0;
            func_00190BA0();
        }
        if (D_001CDA50 > 0) {
            func_00193810(D_00204518, D_0028EC00, D_001CDAA4);
        }
        callback = D_0028EC00;
        if (callback && D_001CDAA4) {
            void *savedGp = EeSwapInGp(&D_0028EC04);

            callback(D_001CDAA4);
            EeSetGp(savedGp);
        }
        D_001CDA74 = 0;
    }
}
