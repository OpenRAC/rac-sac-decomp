/* _sceCd_cbLoop -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Thread of the disc library that runs the callbacks. When the library has put -1 in
 * place of the command number, it clears the state of the library and ends itself.
 * Otherwise it calls the function set by the game with the number of the command that
 * has ended and with the global pointer of the game.
 */

typedef void (*DiscCallback)(int command);

/* above 0: print debug text */
extern int SCE_CD_debug;

/* callback thread */
extern volatile int D_FE_0010AA54;

/* callback semaphore */
extern volatile int D_FE_0010AA60;

/* set while a callback is still to run */
extern volatile int _sceCd_c_cb_sem;

/* command number, or -1 to end the thread */
extern volatile int sceCdCbfunc_num;

/* command that has ended */
extern volatile int sceCdCbfunc_number;

/* function set by the game */
extern volatile DiscCallback D_FE_00256200;

extern void *D_FE_00256204;
extern volatile int D_FE_00256214;
extern const char D_FE_0013EEB0[];
extern int ExitDeleteThread(void);
extern int WaitSema(int semaphore);
extern int scePrintf(const char *format, ...);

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

void _sceCd_cbLoop(void)
{
    while (1) {
        DiscCallback callback;

        WaitSema(D_FE_0010AA60);
        if (sceCdCbfunc_num == -1) {
            _sceCd_c_cb_sem = 0;
            sceCdCbfunc_num = 0;
            D_FE_0010AA54 = 0;
            D_FE_00256214 = 0;
            ExitDeleteThread();
        }
        if (SCE_CD_debug > 0) {
            scePrintf(D_FE_0013EEB0, D_FE_00256200, sceCdCbfunc_number);
        }
        callback = D_FE_00256200;
        if (callback && sceCdCbfunc_number) {
            void *savedGp = EeSwapInGp(&D_FE_00256204);

            callback(sceCdCbfunc_number);
            EeSetGp(savedGp);
        }
        _sceCd_c_cb_sem = 0;
    }
}
