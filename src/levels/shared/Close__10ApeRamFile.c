/* Close__10ApeRamFile -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the file's read state and deletes the file through its virtual
 * destructor. The retail code tests the file pointer before the delete, although
 * it has already written through it.
 */

struct ApeRamFileVtable {
    unsigned char pad_00[0x8];
    short offset_08;            /* 0x08 */
    short pad_0A;
    void (*destroy)(void *file, int flags);    /* 0x0C */
};

struct ApeRamFile {
    unsigned char pad_00[0x100];
    int field_100;              /* 0x100 */
    unsigned char pad_104[0x110 - 0x104];
    struct ApeRamFileVtable *vtable; /* 0x110 */
    unsigned char pad_114[0x118 - 0x114];
    int field_118;              /* 0x118 */
    int field_11C;              /* 0x11C */
};

int Close__10ApeRamFile(struct ApeRamFile *self)
{
    self->field_118 = 0;
    self->field_100 = 0;
    self->field_11C = 0;
    if (self != 0) {
        struct ApeRamFileVtable *vtable = self->vtable;

        vtable->destroy((unsigned char *)self + vtable->offset_08, 3);
    }
    return 0;
}
