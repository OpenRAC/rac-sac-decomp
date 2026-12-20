/* DosDateToTmuDate__19ApeZipDirectoryNodeUiR10ApeZIPTime -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Unpacks a DOS date/time word (date in the high half, time in the low half)
 * into the zip time structure.
 */

typedef struct ApeZIPTime {
    unsigned char sec;      /* 0x0 */
    unsigned char min;      /* 0x1 */
    unsigned char hour;     /* 0x2 */
    unsigned char day;      /* 0x3 */
    unsigned char month;    /* 0x4 */
    char pad_05[0x1];
    unsigned short year;    /* 0x6 */
} ApeZIPTime;

typedef struct ApeZipDirectoryNode ApeZipDirectoryNode;

void DosDateToTmuDate__19ApeZipDirectoryNodeUiR10ApeZIPTime(ApeZipDirectoryNode *self,
                                                            unsigned int dosDate,
                                                            ApeZIPTime *time)
{
    unsigned int date = dosDate >> 16;

    time->day = date & 0x1F;
    time->month = ((date & 0x1E0) / 0x20) - 1;
    time->year = ((date & 0xFE00) / 0x200) + 1980;
    time->hour = (dosDate & 0xF800) / 0x800;
    time->min = (dosDate & 0x7E0) / 0x20;
    time->sec = (dosDate & 0x1F) * 2;
}
