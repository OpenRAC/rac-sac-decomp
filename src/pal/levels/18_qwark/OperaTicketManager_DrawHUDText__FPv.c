/* OperaTicketManager_DrawHUDText__FPv -- 328 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the ticket count, padded to five places, then the points and the
 * floating texts.
 */

#define TICKETS_TEXT 0xA52
#define TICKET_DIGITS 5

extern int D_L18_002144F8;      /* tickets */
extern const char D_L18_0024B400[]; /* "%s: " */
extern const char D_L18_0024B408[];

extern void *memset(void *dst, int value, unsigned int size);
extern unsigned int strlen(const char *s);
extern char *strcat(char *dst, const char *src);
extern int sprintf(char *out, const char *format, ...);
extern char *GetStr__Fi(int id);
extern void HUD_FontPrintRightScaled__FssPCcff(short x, short y, const char *text, float sx, float sy);
extern void OperaTicketManager_DrawPointsText__Fv(void);
extern void OperaTicketManager_DrawFloatingText__Fv(void);

void OperaTicketManager_DrawHUDText__FPv(void *data)
{
    char text[64];
    char number[64];
    char padding[64];
    int count;
    int i;

    memset(text, 0, sizeof(text));
    memset(number, 0, sizeof(number));
    memset(padding, 0, sizeof(padding));

    sprintf(text, D_L18_0024B400, GetStr__Fi(TICKETS_TEXT));
    sprintf(number, D_L18_0024B408, D_L18_002144F8);

    count = TICKET_DIGITS - strlen(number);
    if (count >= 0) {
        for (i = 0; i < count; i++) {
            padding[i] = ' ';
        }
        padding[i] = 0;
        strcat(text, padding);
        strcat(text, number);
    } else {
        strcat(text, number);
    }

    HUD_FontPrintRightScaled__FssPCcff(475, 25, text, 1.0f, 1.0f);
    OperaTicketManager_DrawPointsText__Fv();
    OperaTicketManager_DrawFloatingText__Fv();
}
