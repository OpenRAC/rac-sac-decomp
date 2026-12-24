/* func_001512C0 -- 596 bytes.
 *
 * A function of the boot executable at 0x001512C0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Applies a set of mode bits to a sound. Each group of exclusive bits is
 * replaced only when the argument names one of the group; the two highest
 * bits are always copied. When the virtual query answers yes, the lowest
 * group is also passed on to the attached object. Returns 0, or 33 when there
 * is no object; as in the retail code, that test comes after the first uses of
 * the object.
 */

typedef struct {
    short delta;
    short index;
    int (*func)();
} VirtualEntry;

typedef struct {
    char pad_00[0x1C];
    unsigned int mode; /* 0x1C */
} Attached;

typedef struct Sound {
    char pad_000[0x18];
    unsigned int mode;    /* 0x018 */
    char pad_01C[0x1C];
    unsigned int flags;   /* 0x038 */
    char pad_03C[0x54];
    struct Sound *parent; /* 0x090 */
    char pad_094[0x9C];
    VirtualEntry *vtable; /* 0x130 */
    char pad_134[0x10];
    Attached *attached;   /* 0x144 */
} Sound;

int func_001512C0(Sound *self, unsigned int mode)
{
    if (mode & 7) {
        self->mode &= ~7;
        if (mode & 1) {
            self->mode |= 1;
        } else if (mode & 2) {
            self->mode |= 2;
        } else if (mode & 4) {
            self->mode |= 4;
        }

        if (self->vtable[3].func((char *)self + self->vtable[3].delta)) {
            if (self == 0) {
                return 33;
            }
            if (mode & 6) {
                self->flags &= ~0x48;
                if (self->parent) {
                    self->parent->flags &= ~0x48;
                }
            }
            self->attached->mode &= ~7;
            self->attached->mode |= self->mode & 7;
        }
    }

    if (mode & 0x40000) {
        self->mode &= ~0x80000;
        self->mode |= 0x40000;
    } else if (mode & 0x80000) {
        self->mode &= ~0x40000;
        self->mode |= 0x80000;
    }

    if (mode & 0x100000) {
        self->mode &= ~0x200000;
        self->mode &= ~0x4000000;
        self->mode |= 0x100000;
    } else if (mode & 0x200000) {
        self->mode &= ~0x100000;
        self->mode &= ~0x4000000;
        self->mode |= 0x200000;
    } else if (mode & 0x4000000) {
        self->mode &= ~0x100000;
        self->mode &= ~0x200000;
        self->mode |= 0x4000000;
    }

    if (mode & 0x40000000) {
        self->mode |= 0x40000000;
    } else {
        self->mode &= ~0x40000000;
    }

    if (mode & 0x80000000) {
        self->mode |= 0x80000000;
    } else {
        self->mode &= ~0x80000000;
    }

    if (mode & 8) {
        self->mode &= ~0x10;
        self->mode |= 8;
    } else if (mode & 0x10) {
        self->mode &= ~8;
        self->mode |= 0x10;
    }
    return 0;
}
