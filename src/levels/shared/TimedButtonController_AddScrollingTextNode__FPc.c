/* TimedButtonController_AddScrollingTextNode__FPc -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts a line of text in the first free scrolling text slot and starts it at
 * the bottom of its path.
 */

typedef struct ScrollingTextNode {
    char text[0x20];                        /* 0x00 */
    int y;                                  /* 0x20 */
    float time;                             /* 0x24 */
    unsigned char active;                   /* 0x28 */
} ScrollingTextNode;

extern ScrollingTextNode D_L02_00348CE8[8];
extern char *strcpy(char *dst, const char *src);

void TimedButtonController_AddScrollingTextNode__FPc(char *text)
{
    ScrollingTextNode *node = D_L02_00348CE8;
    ScrollingTextNode *end = node + 8;

    do {
        if (!node->active) {
            node->y = 190;
            node->time = 0.0f;
            strcpy(node->text, text);
            node->active = 1;
            break;
        }
        node++;
    } while (node < end);
}
