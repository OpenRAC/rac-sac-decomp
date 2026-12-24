/* func_001691B8 -- 252 bytes.
 *
 * A function of the boot executable at 0x001691B8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * When the pointer at 0x180 and the flag 0x10 are set, passes that pointer to
 * func_0014A468 and func_0014A498. Rounds the position down to a multiple of
 * the buffer size, keeps the remainder, clears the flags 0x100 and 0x200, calls
 * the virtual function 8 with the rounded position and then the optional
 * callback of the owner. Returns the result of the virtual function.
 */

typedef struct Object Object;

typedef struct VirtualEntry {
    short delta;
    short index;
    int (*function)();
} VirtualEntry;

typedef struct Owner {
    char pad_00[0x968];
    int (*callback)(void *handle, unsigned int position, void *userData);
} Owner;

struct Object {
    char pad_00[0x1C];
    void *userData;             /* 0x01C */
    void *handle;               /* 0x020 */
    char pad_24[0x12C];
    unsigned int bufferPosition; /* 0x150 */
    unsigned int bufferSize;    /* 0x154 */
    int unk_158;
    unsigned int blockSize;     /* 0x15C */
    int unk_160;
    unsigned int position;      /* 0x164 */
    unsigned int unk_168;
    unsigned int unk_16C;
    char pad_170[0x10];
    void *unk_180;
    unsigned int flags;         /* 0x184 */
    Owner *owner;               /* 0x188 */
    char pad_18C[8];
    const VirtualEntry *table;  /* 0x194 */
};

extern int func_0014A468(void *object);
extern int func_0014A498(void *object, int value);

int func_001691B8(Object *self)
{
    unsigned int aligned;
    int result;

    if (self->unk_180 && (self->flags & 0x10)) {
        func_0014A468(self->unk_180);
        func_0014A498(self->unk_180, 0);
    }
    aligned = self->position;
    aligned /= self->bufferSize;
    aligned *= self->bufferSize;
    self->flags &= ~0x100;
    self->flags &= ~0x200;
    self->unk_160 = 0;
    self->unk_158 = 0;
    self->unk_168 = aligned;
    self->bufferPosition = self->position - aligned;
    self->unk_16C = aligned;
    result = self->table[8].function((char *)self + self->table[8].delta, aligned);
    if (self->owner) {
        if (self->owner->callback) {
            self->owner->callback(self->handle, aligned, self->userData);
        }
    }
    return result;
}
