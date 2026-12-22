/* Printf__7ApeFilePCce -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Formats a string and writes it to the file through its virtual Write
 * method; returns the formatted length.
 */

typedef char *va_list;

#define va_start(AP, LASTARG) (AP = ((va_list)__builtin_next_arg(LASTARG) - 0x30))

typedef struct ApeFile ApeFile;

typedef struct ApeFileMethod {
    short delta;
    short index;
    int (*call)(void *self, const void *data, int size, int flags);
} ApeFileMethod;

typedef struct ApeFileVtable {
    ApeFileMethod entries[4];
    ApeFileMethod write; /* 0x20 */
} ApeFileVtable;

struct ApeFile {
    char reserved_0[0x110];
    const ApeFileVtable *vtable; /* 0x110 */
};

extern int Vsnprintf__9ApeStringPciPCcT1(char *out, int size, const char *format, va_list args);

int Printf__7ApeFilePCce(ApeFile *self, const char *format, ...)
{
    char text[0x200];
    va_list args;
    int length;

    va_start(args, format);
    length = Vsnprintf__9ApeStringPciPCcT1(text, sizeof(text), format, args);
    self->vtable->write.call((char *)self + self->vtable->write.delta, text, length, 0);
    return length;
}
