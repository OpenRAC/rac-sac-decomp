/* FILEPACKER_isInited__FP16tFILEPACKER_DATA -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the init bit (bit 0 of the shifted header flags) of the packer
 * data when its format is valid, otherwise 0.
 */

typedef struct FILEPACKER_HDR {
    char pad_00[0x04];
    int flags;           /* 0x04 */
} FILEPACKER_HDR;

typedef struct tFILEPACKER_DATA {
    FILEPACKER_HDR *hdr; /* 0x00 */
} tFILEPACKER_DATA;

extern int FILEPACKER_IsFormatValid__FPUc(void *data);

int FILEPACKER_isInited__FP16tFILEPACKER_DATA(tFILEPACKER_DATA *packer)
{
    FILEPACKER_HDR *hdr;
    int inited;

    inited = 0;
    hdr = packer->hdr;
    if (FILEPACKER_IsFormatValid__FPUc(hdr)) {
        inited = (hdr->flags >> 1) & 1;
    }
    return inited;
}
