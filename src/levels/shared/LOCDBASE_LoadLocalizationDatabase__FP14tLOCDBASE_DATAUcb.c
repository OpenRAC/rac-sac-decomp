/* LOCDBASE_LoadLocalizationDatabase__FP14tLOCDBASE_DATAUcb -- 936 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads one language of the localisation database, from its file or from the
 * copy already in memory, turns its string offsets into addresses and starts the
 * subtitles that follow the strings. Tries again until the language is loaded.
 */

typedef struct tLOCDBASE_DATA {
    unsigned char *table_00;                /* 0x00 */
    unsigned int languages_04;              /* 0x04 */
    unsigned char valid_08;                 /* 0x08 */
    char pad_09[3];
    int language_0C;                        /* 0x0C */
    unsigned int count_10;                  /* 0x10 */
    unsigned char hasIndex_14;              /* 0x14 */
    unsigned char hasUserData_15;           /* 0x15 */
    unsigned char field_16;                 /* 0x16 */
    char pad_17;
    unsigned int colors_18[8];              /* 0x18 */
    unsigned char *buffer_38;               /* 0x38 */
    const char *fileName_3C;                /* 0x3C */
    unsigned int bufferSize_40;             /* 0x40 */
} tLOCDBASE_DATA;

typedef struct LanguageEntry {
    int offset;                             /* 0x00 */
    unsigned int size;                      /* 0x04 */
    int subtitleOffset;                     /* 0x08 */
} LanguageEntry;

extern char D_FE_00126BA8[];
extern char D_FE_00126BD8[];
extern char D_FE_00126BE0[];
extern char D_FE_00126C08[];
extern char D_FE_00126C48[];
extern char D_FE_00126C98[];
extern char D_FE_00126CA0[];

extern int *HIT_fopen_internal__FPCcT0(const char *name, const char *mode);
extern int HIT_fread__FPvUiUiPi(void *buffer, unsigned int size, unsigned int count, int *file);
extern int HIT_fclose__FPi(int *file);
extern int HIT_fseek__FPii9SEEKPARAM(int *file, int offset, int whence);
extern void LOCDBASE_fErrorReports__FPi(int *file);
extern int LOCDBASE_IsFormatValid__FPCUc(const unsigned char *data);
extern int LOCDBASE_IsInRamLocDbase__FP14tLOCDBASE_DATA(tLOCDBASE_DATA *self);
extern int LOCDBASE_IsThisLanguageInitialized__FP14tLOCDBASE_DATAUc(tLOCDBASE_DATA *self, unsigned char language);
extern void LOCDBASE_SetLanguageInitializedFlag__FP14tLOCDBASE_DATAUcb(tLOCDBASE_DATA *self, unsigned char language, int set);
extern void LOCDBASE_DEBUG_pThisToString__FPcP14tLOCDBASE_DATA(char *text, tLOCDBASE_DATA *self);
extern void SUBTITLE_Init__FPv(void *data);

int LOCDBASE_LoadLocalizationDatabase__FP14tLOCDBASE_DATAUcb(tLOCDBASE_DATA *self, unsigned char language, int initSubtitles)
{
    int loaded = 0;

    do {
        int *file = 0;

        LOCDBASE_DEBUG_pThisToString__FPcP14tLOCDBASE_DATA(D_FE_00126BA8, self);
        if (!LOCDBASE_IsInRamLocDbase__FP14tLOCDBASE_DATA(self)) {
            file = HIT_fopen_internal__FPCcT0(self->fileName_3C, D_FE_00126BD8);
            LOCDBASE_SetLanguageInitializedFlag__FP14tLOCDBASE_DATAUcb(self, language, 0);
        }
        LOCDBASE_DEBUG_pThisToString__FPcP14tLOCDBASE_DATA(D_FE_00126BE0, self);
        if (file || LOCDBASE_IsInRamLocDbase__FP14tLOCDBASE_DATA(self)) {
            unsigned char *p;

            if (!LOCDBASE_IsInRamLocDbase__FP14tLOCDBASE_DATA(self)) {
                HIT_fread__FPvUiUiPi(self->buffer_38, 1, 0x100, file);
                LOCDBASE_fErrorReports__FPi(file);
                HIT_fclose__FPi(file);
            }
            p = self->buffer_38;
            self->valid_08 = 0;
            if (LOCDBASE_IsFormatValid__FPCUc(p)) {
                int word;
                int languageCount;
                int i;
                LanguageEntry *entry;
                int offset;
                unsigned int size;
                int subtitleOffset;

                p += 8;
                self->valid_08 = 1;
                word = *(int *)p;
                p += 4;
                self->hasIndex_14 = word & 1;
                self->hasUserData_15 = (word >> 1) & 1;
                self->field_16 = (word >> 2) & 1;
                word = *(int *)p;
                p += 4;
                languageCount = word & 0xFF;
                self->count_10 = (unsigned int)word >> 8;
                if (self->hasIndex_14) {
                    p += 4;
                }
                for (i = 0; i < 8; i++) {
                    self->colors_18[i] = *(unsigned int *)p;
                    p += 4;
                }
                if (self->hasIndex_14) {
                    p += 4;
                }
                entry = (LanguageEntry *)(language * sizeof(LanguageEntry) + (unsigned int)p);
                offset = entry->offset;
                size = entry->size;
                subtitleOffset = entry->subtitleOffset;
                LOCDBASE_DEBUG_pThisToString__FPcP14tLOCDBASE_DATA(D_FE_00126C08, self);
                if (size <= self->bufferSize_40) {
                    unsigned char *subtitles;

                    if (self->hasUserData_15) {
                        p += languageCount * 16;
                    } else {
                        p += languageCount * 12;
                    }
                    if (!LOCDBASE_IsInRamLocDbase__FP14tLOCDBASE_DATA(self)) {
                        file = HIT_fopen_internal__FPCcT0(self->fileName_3C, D_FE_00126BD8);
                    }
                    self->table_00 = LOCDBASE_IsInRamLocDbase__FP14tLOCDBASE_DATA(self) ? self->buffer_38 + offset : p;
                    subtitles = LOCDBASE_IsInRamLocDbase__FP14tLOCDBASE_DATA(self) ? self->buffer_38 + offset + subtitleOffset : p + subtitleOffset;
                    if (LOCDBASE_IsInRamLocDbase__FP14tLOCDBASE_DATA(self)) {
                        p = self->buffer_38 + offset;
                    }
                    if (file || LOCDBASE_IsInRamLocDbase__FP14tLOCDBASE_DATA(self)) {
                        if (!LOCDBASE_IsThisLanguageInitialized__FP14tLOCDBASE_DATAUc(self, language)) {
                            unsigned char *start = p;
                            unsigned int n;

                            if (!LOCDBASE_IsInRamLocDbase__FP14tLOCDBASE_DATA(self)) {
                                HIT_fseek__FPii9SEEKPARAM(file, offset, 2);
                                LOCDBASE_fErrorReports__FPi(file);
                                HIT_fread__FPvUiUiPi(start, 1, size, file);
                                LOCDBASE_fErrorReports__FPi(file);
                                HIT_fclose__FPi(file);
                            }
                            for (n = 0; n < self->count_10; n++) {
                                if (self->hasIndex_14) {
                                    p += 4;
                                }
                                p += 4;
                                *(unsigned char **)p = self->table_00 + *(int *)p;
                                p += 4;
                                if (self->hasUserData_15) {
                                    p += 4;
                                }
                            }
                            LOCDBASE_SetLanguageInitializedFlag__FP14tLOCDBASE_DATAUcb(self, language, 1);
                            LOCDBASE_DEBUG_pThisToString__FPcP14tLOCDBASE_DATA(D_FE_00126C48, self);
                            if (initSubtitles && subtitles - start != size) {
                                SUBTITLE_Init__FPv(subtitles);
                            }
                        }
                        self->language_0C = language;
                        loaded = 1;
                    }
                }
            } else {
                LOCDBASE_DEBUG_pThisToString__FPcP14tLOCDBASE_DATA(D_FE_00126C98, self);
            }
        }
    } while (!loaded);
    LOCDBASE_DEBUG_pThisToString__FPcP14tLOCDBASE_DATA(D_FE_00126CA0, self);
    return loaded;
}
