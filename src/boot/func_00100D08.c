/* func_00100D08 -- 696 bytes.
 *
 * Loads the wad file with the data of the level transitions. Reads the 192-byte
 * header and checks its mark, its version and the memory it needs, reads the
 * packed data to the end of the new block, unpacks it behind the header and
 * records the address of the result. Then it compares the unpacked length and
 * the signature with the header and, when both agree, tells the module about
 * it. Returns 1 on success and 0 after any failure, each with its own message.
 * The unpacker and the module function are supplied from outside the boot
 * executable. As in the retail code, a message about a missing release of the
 * buffer is printed when the block address is 0.
 *
 * The three errors of the header are one macro of the usual do { ... } while (0)
 * kind, and the copy of the header is another one, which sets its target in a
 * group of its own. The groups give no instruction. They show in the order of the
 * statements in front of the copy loop and in the registers of the signature
 * address, the file and the packed data. Other choices of the groups give the same
 * code, so the text only proves that there were such groups.
 *
 * Built with -malign-loops=2. With the usual alignment the compiler puts three
 * empty instructions behind the groups, which the retail code does not have. Other
 * functions of the program need the usual alignment for their loops.
 */

typedef struct {
    char mark[4];                   /* 0x00 */
    int unk_04[13];
    unsigned int signature;         /* 0x38 */
    int version;                    /* 0x3C */
    int length;                     /* 0x40 */
    int packed_length;              /* 0x44 */
    unsigned long unk_48[15];
} WadHeader;

extern WadHeader *D_0019EF20;
extern const char D_001FAF68[];
extern const char D_001FAF90[];
extern const char D_001FAFB8[];
extern const char D_001FAFE0[];
extern const char D_001FAFE8[];
extern const char D_001FB010[];
extern const char D_001FB038[];
extern const char D_001FB068[];
extern const char D_001FB078[];
extern const char D_001FB098[];
extern const char D_001FB0C0[];
extern const char D_001FB100[];
extern const char D_001FB130[];

extern int func_00196038(const char *path, int flags, ...);         /* open */
extern int func_00100670(int fd, void *buffer, int size);           /* read */
extern int func_001962C8(unsigned int fd);                          /* close */
extern int func_00184670(const void *a, const void *b, unsigned int size);
extern void *func_001848AC(void *to, int value, unsigned int size);
extern void *func_001877D8(unsigned int size);                      /* malloc */
extern void func_00187828(void *memory);                            /* free */
extern int func_00186368(const char *fmt, ...);                     /* printf */
extern int func_00000000() __attribute__((weak));

#define HEADER_ERROR(message) \
    do { \
        func_00186368(message); \
        func_001962C8(fd); \
        return 0; \
    } while (0)

#define COPY_HEADER(target, source) \
    do { \
        WadHeader *to; \
        do { \
            to = (target); \
        } while (0); \
        *to = (source); \
    } while (0)

int func_00100D08(void)
{
    WadHeader header;
    unsigned int signature;
    const char *path = D_001FAF68;
    int fd;
    void *memory;
    WadHeader *wad;
    char *packed;
    char *end;
    int length;

    fd = func_00196038(path, 1);
    if (fd < 0) {
        func_00186368(D_001FAF90, path);
        return 0;
    }
    func_001848AC(&header, 0, sizeof(header));
    if (func_00100670(fd, &header, sizeof(header)) != sizeof(header)) {
        HEADER_ERROR(D_001FAFB8);
    }
    if (func_00184670(&header, D_001FAFE0, 4) != 0) {
        HEADER_ERROR(D_001FAFE8);
    }
    if (header.version != 7) {
        HEADER_ERROR(D_001FB010);
    }
    memory = func_001877D8(header.length + 0x20103);
    wad = (WadHeader *)(((int)memory + 63) & ~63);
    end = (char *)wad + header.length + sizeof(header);
    if (wad == 0 || end == 0) {
        func_00186368(D_001FB038);
        func_001962C8(fd);
        return 0;
    }
    packed = (char *)wad + (header.length + sizeof(header)) - header.packed_length + 0x20000;
    packed = (char *)((unsigned int)packed & ~15U);
    COPY_HEADER(wad, header);
    func_00186368(D_001FB068);
    if (func_00100670(fd, packed, header.packed_length) != header.packed_length) {
        func_00186368(D_001FB078);
        func_001962C8(fd);
        return 0;
    }
    func_00186368(D_001FB098);
    length = func_00000000(packed, (char *)wad + sizeof(header), header.packed_length, &signature, 0, 0);
    if (memory == 0)
        func_00186368(D_001FB0C0);
    D_0019EF20 = wad;
    if (fd >= 0)
        func_001962C8(fd);
    if (length != D_0019EF20->length) {
        func_00186368(D_001FB0C0);
        if (wad != 0)
            func_00187828(wad);
        func_00186368(D_001FB100);
        return 0;
    }
    if (D_0019EF20->signature != signature) {
        func_00186368(D_001FB130);
        return 0;
    }
    func_00000000(D_0019EF20);
    return 1;
}
