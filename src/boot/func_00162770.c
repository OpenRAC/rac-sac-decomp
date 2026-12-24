/* func_00162770 -- 196 bytes.
 *
 * A function of the boot executable at 0x00162770; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls virtual function 13 of each voice of the channel with the argument
 * while the lock at 0xE2C of the system is held. Returns the last result, or 0
 * without voices. As in the original, the flag that says the lock is held is
 * tested at the end although it was just set.
 */

typedef struct VirtualEntry {
    short delta;            /* 0x00 */
    short index;            /* 0x02 */
    int (*func)();          /* 0x04 */
} VirtualEntry;

typedef struct Voice {
    char pad_00[0x4C];
    VirtualEntry *vtable;   /* 0x4C */
} Voice;

typedef struct System {
    char pad_000[0xE2C];
    void *lock_E2C;         /* 0xE2C */
} System;

typedef struct Channel {
    System *system;         /* 0x00 */
    char pad_04[0x80];
    int voiceCount;         /* 0x84 */
    Voice *voices[16];      /* 0x88 */
} Channel;

typedef struct LockGuard {
    void *lock;             /* 0x00 */
    int entered;            /* 0x04 */
} LockGuard;

extern int func_0014A258(void *lock);
extern void func_00152540(LockGuard *guard);

static __inline__ void InitGuard(LockGuard *guard, void *lock)
{
    guard->lock = lock;
    guard->entered = 0;
}

static __inline__ void EnterGuard(LockGuard *guard)
{
    func_0014A258(guard->lock);
    guard->entered = 1;
}

static __inline__ void EndGuard(LockGuard *guard)
{
    if (guard->entered) {
        func_00152540(guard);
    }
}

int func_00162770(Channel *self, int value)
{
    LockGuard guard;
    int result = 0;
    int i;

    InitGuard(&guard, self->system->lock_E2C);
    EnterGuard(&guard);
    for (i = 0; i < self->voiceCount; i++) {
        Voice *voice = self->voices[i];

        result = voice->vtable[13].func((char *)voice + voice->vtable[13].delta, value);
    }
    EndGuard(&guard);
    return result;
}
