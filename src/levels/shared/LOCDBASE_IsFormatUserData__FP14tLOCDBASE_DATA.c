/* Check the format stored by this localization record. */

struct LocDatabaseEntry {
    unsigned char prefix[0x38];
    const unsigned char *format;
};

extern unsigned int LOCDBASE_IsFormatUserData__FPCUc(const unsigned char *format);

unsigned int LOCDBASE_IsFormatUserData__FP14tLOCDBASE_DATA(const struct LocDatabaseEntry *entry)
{
    return LOCDBASE_IsFormatUserData__FPCUc(entry->format);
}
