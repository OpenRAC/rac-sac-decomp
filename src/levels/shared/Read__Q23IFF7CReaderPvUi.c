/* Read through ApeFile's virtual method and advance by the bytes read. */

struct ApeFileCompleted;

typedef unsigned int (*ApeFileRead)(void *file, void *data, unsigned int size,
                                    struct ApeFileCompleted *completed);

struct ApeFileVtable {
    unsigned char unknown[0x18];
    short readAdjustment;
    ApeFileRead read;
};

struct ApeFile {
    unsigned char unknown[0x110];
    const struct ApeFileVtable *vtable;
};

struct CReader {
    void *stack;
    struct ApeFile *file;
    unsigned int bytesRead;
};

unsigned int Read__Q23IFF7CReaderPvUi(struct CReader *self, void *data,
                                     unsigned int size)
{
    struct ApeFile *file = self->file;
    const struct ApeFileVtable *vtable = file->vtable;
    unsigned int read = vtable->read((char *)file + vtable->readAdjustment,
                                     data, size, 0);

    self->bytesRead += read;
    return read;
}
