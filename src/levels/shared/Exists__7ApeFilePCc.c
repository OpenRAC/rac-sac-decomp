/* Exists__7ApeFilePCc -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a file exists: tries to open it, with the open errors silenced,
 * and closes it again.
 */

/* Virtual table; each method has the adjustment of `this` in front. */
typedef struct ApeFileVtable {
    char pad_00[0x10];
    short closeDelta;               /* 0x10 */
    short closeIndex;
    int (*close)(void *self);      /* 0x14 */
} ApeFileVtable;

typedef struct ApeFile {
    char pad_000[0x110];
    const ApeFileVtable *vtable;    /* 0x110 */
} ApeFile;

typedef struct ApeFileGlobals {
    unsigned char field_00 : 1;
    unsigned char quiet : 1;
} ApeFileGlobals;

extern ApeFileGlobals _7ApeFile$s_Globals;
extern const char D_FE_00130240[];
extern ApeFile *Open__7ApeFilePCcT1(const char *name, const char *mode);

static __inline__ void Close(ApeFile *self)
{
    const ApeFileVtable *vtable = self->vtable;

    vtable->close((char *)self + vtable->closeDelta);
}

int Exists__7ApeFilePCc(const char *name)
{
    ApeFile *file;

    _7ApeFile$s_Globals.quiet = 1;
    file = Open__7ApeFilePCcT1(name, D_FE_00130240);
    if (file != 0) {
        Close(file);
        _7ApeFile$s_Globals.quiet = 0;
        return 1;
    }
    _7ApeFile$s_Globals.quiet = 0;
    return 0;
}
