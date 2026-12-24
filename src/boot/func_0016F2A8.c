/* func_0016F2A8 -- 200 bytes.
 *
 * A function of the boot executable at 0x0016F2A8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Releases an object made of several parts. When it belongs to a system it is
 * passed to func_0015AB28 and, if the field at 0x138 is set, func_00138AC0 is
 * called on the system's member at 0x94C. Each part then has its field at 0x3C
 * cleared and its virtual function in slot 6 called with 1, and the base
 * function func_0014F2A8 finishes with the second argument; its result is
 * returned.
 */

/* A virtual table entry: adjustment of the object pointer, then the code. */
typedef struct Slot {
    short delta;
    short index;
    int (*func)(void *self, int arg);
} Slot;

typedef struct Part {
    char pad_000[0x3C];
    int unk_3C;             /* 0x03C */
    char pad_040[0xF0];
    Slot *vtable;           /* 0x130 */
} Part;

typedef struct System {
    char pad_000[0x94C];
    int unk_94C;            /* 0x94C */
} System;

typedef struct Object {
    char pad_000[0xA4];
    int count;              /* 0x0A4 */
    Part *parts[16];        /* 0x0A8; up to the next known field */
    int unk_E8;             /* 0x0E8 */
    char pad_0EC[8];
    System *system;         /* 0x0F4 */
    char pad_0F8[0x40];
    int unk_138;            /* 0x138 */
} Object;

extern const char D_00202640[];
extern int func_0015AB28(System *system, Object *object);
extern void func_00138AC0(void *member, const char *file, int line);
extern int func_0014F2A8(Object *self, int flags);

int func_0016F2A8(Object *self, int flags)
{
    int i;

    if (self->system) {
        func_0015AB28(self->system, self);
        if (self->unk_138) {
            func_00138AC0(&self->system->unk_94C, D_00202640, 0);
        }
    }
    for (i = 0; i < self->count; i++) {
        if (self->parts[i]) {
            self->parts[i]->unk_3C = 0;
            self->parts[i]->vtable[6].func((char *)self->parts[i] + self->parts[i]->vtable[6].delta, 1);
            self->parts[i] = 0;
        }
    }
    return func_0014F2A8(self, flags);
}
