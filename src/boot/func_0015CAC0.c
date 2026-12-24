/* func_0015CAC0 -- 388 bytes.
 *
 * A function of the boot executable at 0x0015CAC0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Body of a thread. Enters the number of the thread in the table of the
 * memory object, marks the thread as running and then repeats, while it
 * runs: wait for the semaphore if there is one, call the function given or
 * else the method at table offset 0x08, and sleep if a time is given. At the
 * end the number is taken out of the table and the second semaphore is
 * signalled. The number is asked for a second time if it is 0; the retail code
 * does this too.
 */

typedef struct Pool {
    char pad_00[0x1C];
    int values[32];
    int unk_9C;
    int ids[32];
} Pool;

typedef struct Memory {
    int unk_00;
    Pool *pool;
} Memory;

typedef struct Thread Thread;

typedef struct Method {
    short delta;
    short index;
    int (*function)(void *self);
} Method;

struct Thread {
    char pad_000[0x104];
    int handle;
    int running;
    void *argument;
    void *stack;
    void *wake;
    void *done;
    int (*callback)(void *argument);
    int sleepTime;
    Method *methods;
};

extern Memory *D_001B7E50;
extern int func_00149F08(int *id);
extern int func_0014A468(void *semaphore);
extern int func_0014A498(void *semaphore, int flag);
extern int func_00149E38(int time);

static __inline__ void AddThread(Pool *self, int id)
{
    unsigned int i;

    if (!id) func_00149F08(&id);
    for (i = 1; i < 32; i++) {
        if (id == self->ids[i]) break;
        if (!self->ids[i]) {
            self->ids[i] = id;
            self->values[i] = 0;
            break;
        }
    }
}

static __inline__ void RemoveThread(Pool *self, int id)
{
    int i;

    for (i = 1; i < 32; i++) {
        if (id == self->ids[i]) {
            self->values[i] = 0;
            self->ids[i] = 0;
            break;
        }
    }
}

void func_0015CAC0(Thread *self)
{
    int id;

    func_00149F08(&id);
    AddThread(D_001B7E50->pool, id);
    self->running = 1;
    do {
        if (self->wake) func_0014A468(self->wake);
        if (self->running) {
            if (self->callback) {
                self->callback(self->argument);
            } else {
                self->methods[1].function((char *)self + self->methods[1].delta);
            }
            if (self->sleepTime) func_00149E38(self->sleepTime);
        }
    } while (self->running);
    RemoveThread(D_001B7E50->pool, id);
    func_0014A498(self->done, 0);
}
