/* TimedButtonController_DrawScrollingTextNodes__Fv -- 344 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves every active scrolling text up by one pixel, fades it out over the last
 * quarter of its second, prints it and frees the slot when its time is over.
 */

typedef struct ScrollingTextNode {
    char text[0x20];                        /* 0x00 */
    int y;                                  /* 0x20 */
    float time;                             /* 0x24 */
    unsigned char active;                   /* 0x28 */
} ScrollingTextNode;

extern ScrollingTextNode D_L02_00348CE8[8];
extern void HUD_FontSetColor__FUi(unsigned int color);
extern void HUD_FontPrintRight__FssPCc(short x, short y, const char *text);

static __inline__ int Lerp(const int *from, const int *to, float t)
{
    return (int)((*to - *from) * t) + *from;
}

void TimedButtonController_DrawScrollingTextNodes__Fv(void)
{
    unsigned int i;

    for (i = 0; i < 8; i++) {
        ScrollingTextNode *node = &D_L02_00348CE8[i];

        if (node->active) {
            unsigned int color;

            node->y--;
            node->time += 1.0f / 25.0f;
            if (node->time > 1.0f) {
                node->time = 1.0f;
            }
            color = 0xFFFFFFFF;
            if (node->time > 0.75f) {
                int from = 255;
                int to = 0;

                color = (Lerp(&from, &to, (node->time - 0.75f) * 4.0f) << 24) | 0xFFFFFF;
            }
            HUD_FontSetColor__FUi(color);
            HUD_FontPrintRight__FssPCc(450, node->y, node->text);
            HUD_FontSetColor__FUi(0xFFFFFFFF);
            if (node->time >= 1.0f) {
                node->active = 0;
            }
        }
    }
}
