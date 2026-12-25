/* func_00103F28 -- 100 bytes.
 *
 * A function of the boot executable at 0x00103F28; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Leaves the transition: calls the method in slot 10 of the current transition,
 * if there is one, and, when the global word D_001AAE30 is set, clears it, calls
 * func_00100338, whose body is empty, and clears flag 0x20 of the global state.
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
    void (*call)(void *self);
} Method;

typedef struct {
    char pad_00[0x64];
    const Method *methods;      /* 0x64 */
} Transition;

extern int D_001AAE30;
extern Transition *D_001AAE6C;
extern void func_00100338(void);

static __inline__ void Leave(Transition *self)
{
    const Method *method = &self->methods[10];

    method->call((char *)self + method->delta);
}

void func_00103F28(void)
{
    if (D_001AAE6C != 0)
        Leave(D_001AAE6C);
    if (D_001AAE30 != 0) {
        D_001AAE30 = 0;
        func_00100338();
        D_00206320.flags &= ~0x20;
    }
}
