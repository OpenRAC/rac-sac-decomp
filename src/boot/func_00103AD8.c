/* func_00103AD8 -- 708 bytes.
 *
 * A function of the boot executable at 0x00103AD8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Runs one frame of the level transition. While the level module is loading
 * (step 4) and until the level is ready and the transition is complete (step 5)
 * it calls three methods of the transition with the time step; in steps 5 and 6
 * func_00103610 first gives it the value 1 when func_001002C8 returns less than
 * 1500000. When the module is loaded it starts the game thread. Step 6 lasts
 * until frame 25 and then requests state 5. Step 3 does nothing. func_00103F90,
 * which is called first, is empty. The results of func_001041E8 and
 * func_00100A18 are not used.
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

typedef struct Transition Transition;

typedef struct {
    short delta;
    short index;
    int (*call)();
} Method;

struct Transition {
    char pad_00[0x64];
    const Method *methods;      /* 0x64 */
};

extern int D_001AAE3C;                      /* step */
extern int D_001AAE50;                      /* transition mode */
extern Transition *D_001AAE6C;
extern int D_001AAE74;                      /* frames */
extern int func_00100298(void);
extern int func_001002C8(void);
extern int func_00100A18(void);
extern void func_00103610(Transition *self, int value);
extern void func_001039E0(int value);
extern void func_00103F90(void);
extern int func_001041E8(void);

#define FRAME_STEP (3.0f * (1.0f / 60.0f))

#define CALL_STEP(object, slot, dt) \
    { \
        Transition *self = (object); \
        const Method *method = &self->methods[slot]; \
        ((void (*)(void *, float))method->call)((char *)self + method->delta, (dt)); \
    }

/* Runs one frame of the current transition. */
#define RUN_TRANSITION() \
    { \
        float dt = FRAME_STEP; \
        CALL_STEP(D_001AAE6C, 5, dt) \
        CALL_STEP(D_001AAE6C, 4, dt) \
        CALL_STEP(D_001AAE6C, 2, dt) \
    }

static __inline__ int IsComplete(Transition *self)
{
    const Method *method = &self->methods[9];

    return ((int (*)(void *))method->call)((char *)self + method->delta);
}

void func_00103AD8(void)
{
    int flight = 1;               /* the mode that func_00103FF0 sets */

    D_001AAE74++;
    func_00103F90();
    switch (D_001AAE3C) {
    case 3:
        break;
    case 4:
        if (D_001AAE50 == flight)
            RUN_TRANSITION()
        if (func_00100298() != -1) {
            D_001AAE3C = 5;
            D_00206320.level = -1;
            D_00206320.level_state = 1;
            func_001041E8();
        }
        break;
    case 5: {
        int complete = 1;

        if (D_001AAE50 == flight) {
            if ((unsigned int)func_001002C8() < 1500000)
                func_00103610(D_001AAE6C, 1);
            RUN_TRANSITION()
            complete = IsComplete(D_001AAE6C);
        }
        if (D_00206320.level_state == 2 && complete) {
            D_001AAE74 = 0;
            D_001AAE3C = 6;
        }
        break;
    }
    case 6:
        if (D_001AAE50 == flight) {
            if ((unsigned int)func_001002C8() < 1500000)
                func_00103610(D_001AAE6C, 1);
            RUN_TRANSITION()
        }
        if (D_001AAE74 == 25)
            func_001039E0(5);
        break;
    }
    func_00100A18();
}
