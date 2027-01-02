/* SUBTITLE_FindSubtitle__FiiUiPbT3 -- 1172 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Finds the text of the subtitle that a scene shows at the given frame, or 0. A text that is
 * too long for the screen is split at the end of a sentence, at a comma or at a space, and
 * the part for this moment is copied and returned. A subtitle stays for at least 90 frames
 * of the original rate. The two flags tell whether the whole text is returned, and whether
 * the subtitle is the special empty one. The retail code also counts the characters twice
 * in the splitting loop. The names of the static data are ours; the compiler orders some
 * address loads by name. The variable for the line is cleared where it is declared and set before
 * its first use: no instruction is left of the first value, but without it the compiler reads the
 * parameter again where the retail code reads the copy.
 */

typedef struct Subtitle {
    int text;                       /* 0x00 */
    unsigned int time;              /* 0x04 */
} Subtitle;

typedef struct SubtitleTable {
    int count;                      /* 0x00 */
    int unk_04;                     /* 0x04 */
    int unk_08;                     /* 0x08 */
    int *start;                     /* 0x0C */
} SubtitleTable;

typedef struct GlobalView {
    char pad_00[0x0C];
    int subtitles;                  /* 0x0C */
} GlobalView;

extern GlobalView *pGV;
extern SubtitleTable g_Subtitles;
extern float g_cpf;
extern float subtitleRate_FE_FB7D4;
extern float updateRate_FE_FB7D8;
extern unsigned char isOver_FE_FB7DC;
extern Subtitle *lastSubtitle_FE_FB7E0;
extern signed char nextBuffer_FE_FB7E4;
extern unsigned int lastStart_FE_FB7E8;
extern unsigned int lastEnd_FE_FB7EC;
extern char parts_FE_1444D0[4][0x80];
extern char wholeText_FE_1446D0[0x100];
extern Subtitle *SUBTITLE_FindSubtitleStruct__FiiUi(int scene, int index, unsigned int time);
extern int SUBTITLE_IsSubtitleOutOfTimeToNextSubtitle__FiiUi(int scene, int index, unsigned int time);
extern char *GetStr__Fi(int id);
extern unsigned int fptoui(float value);
extern unsigned int strlen(const char *text);
extern char *strncpynull__FPcPCcUi(char *to, const char *from, unsigned int size);

static __inline__ int GetTextTime(const char *text)
{
    if (text != 0) {
        return (int)(strlen(text) * g_cpf);
    }
    return 0;
}

char *SUBTITLE_FindSubtitle__FiiUiPbT3(int scene, int index, unsigned int frame, unsigned char *whole, unsigned char *empty)
{
    int line = 0;

    frame = frame * subtitleRate_FE_FB7D4 / updateRate_FE_FB7D8;

    line = index;
    if (pGV->subtitles == 0 || scene >= g_Subtitles.count - 1) {
        return 0;
    }
    index = line + g_Subtitles.start[scene];
    if (index < g_Subtitles.start[scene + 1]) {
        Subtitle *subtitle = SUBTITLE_FindSubtitleStruct__FiiUi(scene, line, frame);

        if (subtitle != 0) {
            char *text;
            unsigned int length;
            unsigned int shown;

            if (lastSubtitle_FE_FB7E0 != subtitle) {
                isOver_FE_FB7DC = SUBTITLE_IsSubtitleOutOfTimeToNextSubtitle__FiiUi(scene, line, frame);
                lastSubtitle_FE_FB7E0 = subtitle;
            }
            if (empty != 0) {
                *empty = subtitle->text == 0x1994;
            }
            if (isOver_FE_FB7DC) {
                strncpynull__FPcPCcUi(wholeText_FE_1446D0, GetStr__Fi(subtitle->text), 0x100);
                if (whole != 0) {
                    *whole = 1;
                }
                return wholeText_FE_1446D0;
            }
            text = GetStr__Fi(subtitle->text);
            length = strlen(text);
            shown = GetTextTime(text);
            if (shown < (unsigned int)(subtitleRate_FE_FB7D4 * 90.0f / updateRate_FE_FB7D8)) {
                shown = (unsigned int)(subtitleRate_FE_FB7D4 * 90.0f / updateRate_FE_FB7D8);
            }
            if (frame - subtitle->time < shown) {
                unsigned int start = 0;
                unsigned int end = length;

                if (length > 0x46) {
                    unsigned int i;
                    unsigned int column;
                    unsigned int lineStart = 0;
                    unsigned int sentence = 0;
                    unsigned int comma = 0;
                    unsigned int space = 0;
                    unsigned int last;

                    for (i = 0, column = 0; i < length; column++, i++) {
                        if (text[i] == '.' && text[i + 1] == ' ') {
                            sentence = i;
                        } else if (text[i] == '!') {
                            sentence = i;
                        } else if (text[i] == ',') {
                            comma = i;
                        } else if (text[i] == ' ') {
                            space = i;
                        }
                        if (column - lineStart >= 0x46) {
                            unsigned int split;

                            if (sentence >= 0x10) {
                                split = sentence;
                            } else if (comma >= 0x10) {
                                split = comma;
                            } else {
                                split = space;
                            }

                            if (split > lineStart) {
                                if (fptoui(g_cpf * split) > frame - subtitle->time) {
                                    last = split + 1;
                                    goto found;
                                }
                                lineStart = split;
                                lineStart++;
                                sentence = 0;
                                comma = 0;
                                space = 0;
                            }
                        }
                    }
                    last = length;
found:
                    start = lineStart;
                    end = last;
                    strncpynull__FPcPCcUi(parts_FE_1444D0[nextBuffer_FE_FB7E4], text + start, end + 1 - start);
                    text = parts_FE_1444D0[nextBuffer_FE_FB7E4];
                } else {
                    strncpynull__FPcPCcUi(parts_FE_1444D0[nextBuffer_FE_FB7E4], text, end + 1);
                    text = parts_FE_1444D0[nextBuffer_FE_FB7E4];
                }
                nextBuffer_FE_FB7E4 = (nextBuffer_FE_FB7E4 + 1) & 3;
                if (start != lastStart_FE_FB7E8 || end != lastEnd_FE_FB7EC) {
                    lastStart_FE_FB7E8 = start;
                    lastEnd_FE_FB7EC = end;
                }
                if (whole != 0) {
                    *whole = 0;
                }
                return text;
            }
        }
        if (whole != 0) {
            *whole = 0;
        }
    }
    return 0;
}
