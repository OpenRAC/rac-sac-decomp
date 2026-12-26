/* Open__Q23IFF7CReaderP7ApeFileQ33IFF7CReader5Flags -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Attaches the reader to an open file: keeps the flags, sets the count of bytes read to zero and
 * takes the swap flag from the global swap mode. As in the retail code, the flags are first stored as
 * given, then stored again with the swap flag set or cleared. Returns 1.
 */

typedef struct ApeFile ApeFile;

typedef struct ReaderFlags {
    unsigned char bits;                     /* 2: swap the bytes of the data */
} ReaderFlags;

typedef struct CReader {
    void *stack;                            /* 0x00 */
    ApeFile *file;                          /* 0x04 */
    unsigned int bytesRead;                 /* 0x08 */
    ReaderFlags flags;                      /* 0x0C */
} CReader;

extern unsigned char _3IFF$s_iffSwapDataMode;

/* Sets or clears one flag. */
static __inline__ void SetFlag(ReaderFlags *flags, int flag, int on)
{
    flags->bits &= ~flag;
    flags->bits |= on ? flag : 0;
}

int Open__Q23IFF7CReaderP7ApeFileQ33IFF7CReader5Flags(CReader *self, ApeFile *file, ReaderFlags flags)
{
    self->file = file;
    self->bytesRead = 0;
    self->flags = flags;
    SetFlag(&self->flags, 2, _3IFF$s_iffSwapDataMode);
    return 1;
}
