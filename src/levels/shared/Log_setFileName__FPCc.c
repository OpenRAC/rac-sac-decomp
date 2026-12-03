/* Copy the supplied path into the log filename buffer. */

extern char D_FE_001086B8[];
extern char *strcpy(char *destination, const char *source);

char *Log_setFileName__FPCc(const char *filename)
{
    return strcpy(D_FE_001086B8, filename);
}
