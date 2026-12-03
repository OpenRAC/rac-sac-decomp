/* Close the file using its virtual close operation. */

struct FileVtable {
    unsigned char prefix[0x10];
    short adjustment;
    int (*close)(void *file);
};

struct ApeFile {
    unsigned char prefix[0x110];
    const struct FileVtable *vtable;
};

int HIT_fclose__FPi(struct ApeFile *file)
{
    const struct FileVtable *vtable = file->vtable;

    return vtable->close((unsigned char *)file + vtable->adjustment);
}
