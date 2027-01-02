/* MEMCARDCLIENT_CreateDetailString__FPcUiUiUiUib -- 904 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Writes the description of a saved game: the planet name, the bolts, the play
 * time and, for a finished or partly finished game, a line about the progress.
 * A 512 byte buffer is cleared and never used, and the terminators are written
 * into six texts whose returned pointers are dropped; the texts are fetched
 * again when they are printed. The results of the sprintf calls that fill the
 * local buffers and of the last one are dropped.
 */

extern void *memset(void *dst, int value, unsigned int size);
extern int sprintf(char *out, const char *format, ...);
extern char *GAMELOCDBASE_GetCitPlanName__FUib(unsigned int level, int upper);
extern char *GetStr__Fi(int id);

/* A text starts with its length in two bytes, high byte first. */
static __inline__ char *TerminateText(char *text)
{
    int length = (unsigned char)text[1] | ((unsigned char)text[0] << 8);

    text[length++] = 0;
    text[length] = 0;
    return text + 2;
}

static __inline__ unsigned int FramesToSeconds(unsigned int frames, unsigned int rate)
{
    return frames / rate;
}

int MEMCARDCLIENT_CreateDetailString__FPcUiUiUiUib(char *out, unsigned int frames, unsigned int bolts,
    unsigned int level, unsigned int percent, int finished)
{
    char buffer[0x200];
    char time[0x20];
    char name[0x80];
    char boltText[0x20];
    char detail[0x20];
    unsigned int seconds;
    unsigned int minutes;
    unsigned int hours;
    char *text;
    int length;
    int hasDetail;

    memset(buffer, 0, sizeof(buffer));
    seconds = FramesToSeconds(frames, 25);
    minutes = seconds / 60 % 60;
    hours = seconds / 3600;
    if (hours > 99) {
        hours = 99;
        minutes = 59;
    }
    memset(time, 0, sizeof(time));
    sprintf(time, "%02d:%02d", hours, minutes);

    memset(name, 0, sizeof(name));
    text = GAMELOCDBASE_GetCitPlanName__FUib(level, 1);
    if (text != 0) {
        sprintf(name, "%s", TerminateText(text));
    }

    if (bolts > 99999999) {
        bolts = 99999999;
    }
    memset(boltText, 0, sizeof(boltText));
    sprintf(boltText, "%08d", bolts);

    TerminateText(GetStr__Fi(0xAF9));
    TerminateText(GetStr__Fi(0xAFA));
    TerminateText(GetStr__Fi(0xAFB));
    TerminateText(GetStr__Fi(0xAFC));
    TerminateText(GetStr__Fi(0xAFD));
    TerminateText(GetStr__Fi(0xAFE));

    length = sprintf(out, GetStr__Fi(0xAFA) + 2, name);
    text = GetStr__Fi(0xAFC);
    out[length++] = '\n';
    length += sprintf(out + length, text + 2, boltText);
    length += sprintf(out + length, GetStr__Fi(0xAFB) + 2, time);

    memset(detail, 0, sizeof(detail));
    hasDetail = 0;
    if (finished) {
        sprintf(detail, GetStr__Fi(0xAFE) + 2);
        hasDetail = 1;
    } else if (percent != 0) {
        char number[0x20];
        unsigned int shown;

        memset(number, 0, sizeof(number));
        shown = percent < 100 ? percent : 99;
        sprintf(number, "%02d", shown);
        sprintf(detail, GetStr__Fi(0xAFD) + 2, number);
        hasDetail = 1;
    }
    if (hasDetail) {
        out[length++] = '\n';
        sprintf(out + length, detail);
    }
    return 1;
}
