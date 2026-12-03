/* FE.REL 0x0A2CF8, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x0A2CF8.
 * The same-size candidate stores the file before the flag byte and branches
 * on the global byte. Identify the original flag type and bit update from
 * its callers before retrying.
 */

/* Attach a file, reset the byte count and apply the reader's global flag. */

struct ApeFile;

struct CReader {
    void *stack;
    struct ApeFile *file;
    unsigned int bytesRead;
    unsigned char flags;
};

extern unsigned char D_FE_2480AC;

int Open__Q23IFF7CReaderP7ApeFileQ33IFF7CReader5Flags(struct CReader *self,
                                                    struct ApeFile *file,
                                                    unsigned int flags)
{
    unsigned char effective;

    self->flags = flags;
    self->file = file;
    self->bytesRead = 0;
    effective = flags & 0xFD;
    self->flags = D_FE_2480AC ? effective | 2 : effective;
    return 1;
}
