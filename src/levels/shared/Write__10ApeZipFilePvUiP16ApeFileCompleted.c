/* Write__10ApeZipFilePvUiP16ApeFileCompleted -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Files inside a zip cannot be written: formats a debug message about the attempt
 * and returns 0. The formatted text is dropped.
 */

typedef struct ApeZipFile {
    char name[0x110];           /* 0x000 */
} ApeZipFile;

typedef struct ApeFileCompleted ApeFileCompleted;

extern const char *Make__9ApeStringPCce(const char *format, ...);

int Write__10ApeZipFilePvUiP16ApeFileCompleted(ApeZipFile *self, void *buffer, unsigned int size, ApeFileCompleted *completed)
{
    Make__9ApeStringPCce("%s - Write %d bytes to %x\n", self->name, size, buffer);
    return 0;
}
