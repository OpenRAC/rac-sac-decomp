/* func_00169180 -- 52 bytes.
 *
 * A function of the boot executable at 0x00169180; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the flag 0x40 of the object, then calls the virtual function 9.
 */

typedef struct Object Object;

typedef struct VirtualEntry {
    short delta;
    short index;
    int (*function)();
} VirtualEntry;

struct Object {
    char pad_00[0x184];
    int flags;                  /* 0x184 */
    char pad_188[0xC];
    const VirtualEntry *table;  /* 0x194 */
};

int func_00169180(Object *self)
{
    self->flags |= 0x40;
    return self->table[9].function((char *)self + self->table[9].delta);
}
