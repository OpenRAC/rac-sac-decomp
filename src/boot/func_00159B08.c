/* func_00159B08 -- 632 bytes.
 *
 * A function of the boot executable at 0x00159B08; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Updates the system once. It measures the time since the last call, adds it to
 * the clocks, runs the parts of the system in turn, calls the update functions of
 * the output and of the globals when they are set (the second at most once per
 * 1000 units of time) and clears the two change marks of every listener. Returns
 * 78 when the system is not initialised, the first error code of a part, or 0.
 * When the time has wrapped around, the time itself is taken for the difference.
 * The output is tested a second time where the address of its state is formed.
 * The results of the timer, clock, event and globals calls and of func_001539C8
 * are not used.
 */

typedef struct Globals {
    char pad_00[0x14];
    unsigned int time;              /* 0x14 */
    unsigned int lastTime;          /* 0x18 */
    char pad_1C[4];
    int (*callback)(void *system, int a, int b, int c); /* 0x20 */
} Globals;
typedef struct OutputState {
    int unk_00;
    int unk_04;                     /* 0x20 of Output */
    char pad_08[8];
    int unk_10;                     /* 0x2C of Output */
} OutputState;
typedef struct Output {
    char pad_00[0x1C];
    OutputState state;              /* 0x1C */
    char pad_30[0x2C];
    int unk_5C;                     /* 0x5C */
    char pad_60[0x14];
    int (*update)(OutputState *state); /* 0x74 */
    char pad_78[0x80];
    int unk_F8;                     /* 0xF8 */
} Output;
typedef struct Listener {
    char pad_00[0x6C];
    int moved;                      /* 0x6C */
    int turned;                     /* 0x70 */
} Listener;
typedef struct System {
    char pad_000[0x10];
    int initialized;                /* 0x010 */
    char pad_014[8];
    unsigned int flags;             /* 0x01C */
    char pad_020[0x4D0];
    Output *output;                 /* 0x4F0 */
    char pad_4F4[8];
    int rate;                       /* 0x4FC */
    char pad_500[0x10];
    void *secondOutput;             /* 0x510 */
    char pad_514[0xC];
    long long clock;                /* 0x520 */
    Listener listeners[4];          /* 0x528 */
    int listenerCount;              /* 0x6F8 */
    char pad_6FC[0x168];
    int timer[14];                  /* 0x864 */
    unsigned int lastTime;          /* 0x89C */
    char pad_8A0[0x18];
    unsigned int callbackTime;      /* 0x8B8 */
} System;

extern Globals *D_001B7E50;
extern int func_0015D090(void *timer);
extern int func_0015D0C0(void *timer, int value);
extern int func_0015D240(void *timer, int value);
extern int func_00149E08(unsigned int *time);
extern int func_0016AD98(void *output);
extern int func_00153B38(System *self, int delta);
extern int func_001543F8(System *self, int delta);
extern int func_0014A4E0(int *state);
extern int func_00160A00(void);
extern int func_001539C8(System *self);
extern int func_0015CFD0(void *event, int value);

int func_00159B08(System *self)
{
    unsigned int now;
    unsigned int last;
    unsigned int elapsed;
    int delta;
    int result;
    int i;

    if (!self->initialized) return 78;
    func_0015D090(self->timer);
    if (!self->lastTime) func_00149E08(&self->lastTime);
    func_00149E08(&now);
    last = self->lastTime;
    self->lastTime = now;
    delta = now;
    elapsed = now - last;
    if (now >= last) delta = elapsed;
    if (self->secondOutput) {
        result = func_0016AD98(self->secondOutput);
        if (result) return result;
    }
    result = func_00153B38(self, delta);
    if (result) return result;
    result = func_001543F8(self, delta);
    if (result) return result;
    func_00149E08(&D_001B7E50->lastTime);
    D_001B7E50->time += delta;
    self->clock += (unsigned long long)((long long)delta * self->rate) / 1000;
    if (self->output && self->output->update) {
        func_0015D240(self->timer, 1);
        self->output->state.unk_04 = 0;
        result = self->output->update(self->output ? &self->output->state : 0);
        if (result) return result;
        func_0015D240(self->timer, 0);
    }
    if (D_001B7E50->callback) {
        if (self->callbackTime >= 1000) {
            int state;
            self->callbackTime = 0;
            state = 0;
            result = func_0014A4E0(&state);
            if (result) return result;
            if (state) {
                self->output->state.unk_10 = 0;
                D_001B7E50->callback(self, 0, 0, 0);
            }
        }
        self->callbackTime += delta;
    }
    for (i = 0; i < self->listenerCount; i++) {
        self->listeners[i].moved = 0;
        self->listeners[i].turned = 0;
    }
    result = func_00160A00();
    if (result) return result;
    func_0015D0C0(self->timer, 95);
    if (self->flags & 1) func_001539C8(self);
    if (self->flags & 0x400000) {
        if (self->output->unk_5C) func_0015CFD0(&self->output->unk_F8, 0);
    }
    return 0;
}
