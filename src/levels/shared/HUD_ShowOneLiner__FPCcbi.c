/* HUD_ShowOneLiner__FPCcbi -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows a one line message unless new ones are still held back after the last
 * one was hidden, and asks for the opening sound when the text is a new one.
 * The result of the string copy is not used.
 */

extern unsigned char D_L01_0025CD10;
extern int D_L01_0025CD0C;
extern int D_L01_0025CD14;
extern unsigned char D_L01_0025CE80;
extern const char *D_L01_0025CE84;
extern char D_L01_003A2FD8[];

extern char *strcpy(char *dst, const char *src);
extern void HUDONELINER_CalculateBoxParameters__Fv(void);

void HUD_ShowOneLiner__FPCcbi(const char *text, int flag, int time)
{
    if (text != 0 && D_L01_0025CD14 == 0) {
        D_L01_0025CD10 = flag;
        strcpy(D_L01_003A2FD8, text);
        D_L01_0025CD0C = time;
        HUDONELINER_CalculateBoxParameters__Fv();
        if (D_L01_0025CE84 != text) {
            D_L01_0025CE84 = text;
            D_L01_0025CE80 = 1;
        }
    }
}
