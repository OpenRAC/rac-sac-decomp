/* func_00103FF0 -- 268 bytes.
 *
 * A function of the boot executable at 0x00103FF0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Starts the change to another level. Level -2 only sets step 3 and clears a
 * global word. Otherwise it resets the load progress, starts loading the level
 * module, prepares the transition object for the new and the previous level and
 * sets step 4. The results of func_001041B0 and of func_00103FC8, which tells
 * whether the level has been seen, are not used.
 */

typedef struct {
    int unk_00;
    int level;                  /* 0x04 */
    int previous_level;         /* 0x08 */
    char pad_0C[0x0C];
    int level_state;            /* 0x18 */
    char pad_1C[0x14];
    int flags;                  /* 0x30 */
} Globals;

extern Globals D_00206320;

typedef struct {
    short delta;
    short index;
    void (*call)();
} Method;

typedef struct {
    char pad_00[0x54];
    int initialized;            /* 0x54 */
    char pad_58[0x0C];
    const Method *methods;      /* 0x64 */
} Transition;

extern int D_0019EF1C;
extern int D_001AAE3C;                      /* step */
extern int D_001AAE4C;
extern int D_001AAE50;                      /* transition mode */
extern Transition *D_001AAE6C;
extern Transition D_0023E3E8;
extern void func_001002B0(void);
extern void func_00103610(Transition *self, int value);
extern int func_00103FC8(unsigned int level);
extern int func_001041B0(int level);

static __inline__ void Call(Transition *self, int slot)
{
    const Method *method = &self->methods[slot];

    ((void (*)(void *))method->call)((char *)self + method->delta);
}

static __inline__ void CallLevel(Transition *self, int slot, int level)
{
    const Method *method = &self->methods[slot];

    ((void (*)(void *, int))method->call)((char *)self + method->delta, level);
}

void func_00103FF0(void)
{
    if (D_00206320.level == -2) {
        D_001AAE3C = 3;
        D_0019EF1C = 0;
        return;
    }
    func_001002B0();
    func_001041B0(D_00206320.level);
    func_00103FC8(D_00206320.level);
    D_001AAE50 = 1;
    D_001AAE6C = &D_0023E3E8;
    if (D_001AAE6C->initialized == 0)
        Call(D_001AAE6C, 1);
    CallLevel(D_001AAE6C, 7, D_00206320.level);
    CallLevel(D_001AAE6C, 8, D_00206320.previous_level);
    func_00103610(D_001AAE6C, 0);
    Call(D_001AAE6C, 6);
    D_001AAE3C = 4;
    D_001AAE4C = 0;
}
