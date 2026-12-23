/* FILEPACKER_initData__FP16tFILEPACKER_DATAPUc -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Attaches a packed file to its access structure and, on first use, turns the offsets
 * of its entries into addresses. Returns the file, or 0 when its format is not valid.
 */

typedef struct FILEPACKER_ENTRY {
    int offset;                     /* 0x00: from the header, an address once inited */
    int size;                       /* 0x04 */
} FILEPACKER_ENTRY;

typedef struct FILEPACKER_HDR {
    char pad_00[4];
    unsigned int flags;             /* 0x04: 1 longer header, 2 inited, 4 streaming */
    unsigned int size;              /* 0x08 */
    int count;                      /* 0x0C */
} FILEPACKER_HDR;

typedef struct tFILEPACKER_DATA {
    FILEPACKER_HDR *hdr;            /* 0x00 */
    int count;                      /* 0x04 */
    int file;                       /* 0x08 */
} tFILEPACKER_DATA;

extern void *memset(void *dst, int value, unsigned int size);
extern int FILEPACKER_IsFormatValid__FPUc(void *data);
extern int FILEPACKER_isInited__FP16tFILEPACKER_DATA(tFILEPACKER_DATA *packer);

void *FILEPACKER_initData__FP16tFILEPACKER_DATAPUc(tFILEPACKER_DATA *packer, unsigned char *data)
{
    FILEPACKER_HDR *hdr;

    memset(packer, 0, sizeof(tFILEPACKER_DATA));
    hdr = (FILEPACKER_HDR *)data;
    if (FILEPACKER_IsFormatValid__FPUc(hdr)) {
        unsigned int *flags = &hdr->flags;
        int count;
        int isLong;
        int i;

        packer->hdr = hdr;
        count = hdr->count;
        isLong = *flags & 1;
        packer->count = count;
        data = (unsigned char *)hdr + 0x10;
        if (*flags & 4) {
            *flags |= 2;
        } else {
            if (isLong) {
                data = (unsigned char *)hdr + 0x14;
            }
            packer->file = 0;
            if (!FILEPACKER_isInited__FP16tFILEPACKER_DATA(packer)) {
                for (i = 0; i < count; i++) {
                    FILEPACKER_ENTRY *entry = (FILEPACKER_ENTRY *)data;

                    entry->offset = (int)hdr + entry->offset;
                    data += sizeof(FILEPACKER_ENTRY);
                }
                *flags |= 2;
            }
        }
    } else {
        hdr = 0;
    }
    return hdr;
}
