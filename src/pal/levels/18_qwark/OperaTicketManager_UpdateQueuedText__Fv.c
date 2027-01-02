/* OperaTicketManager_UpdateQueuedText__Fv -- 264 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Every half second moves one queued ticket value into a free floating text
 * entry and works out how fast that text has to count.
 */

typedef struct PointsText {
    int points;                             /* 0x00 */
    int y;                                  /* 0x04 */
    float scale;                            /* 0x08 */
    int step;                               /* 0x0C */
    int remaining;                          /* 0x10 */
    unsigned char active;                   /* 0x14 */
    char pad_15[3];
} PointsText;

extern int D_L18_00214500;                  /* number of queued values */
extern struct {
    unsigned int value;
} D_L18_00214504;                           /* next value to take */
extern float D_L18_00214508;                /* time since the last text */
extern PointsText D_L18_0034D588[16];
extern int D_L18_0034D708[16];              /* queued values */

void OperaTicketManager_UpdateQueuedText__Fv(void)
{
    D_L18_00214508 += 1.0f / 25.0f;
    if (D_L18_00214508 >= 0.5f && D_L18_00214500 > 0) {
        unsigned int i;

        for (i = 0; i < 16; i++) {
            PointsText *text = &D_L18_0034D588[i];

            if (!text->active) {
                text->active = 1;
                text->points = D_L18_0034D708[D_L18_00214504.value];
                text->remaining = (int)__builtin_fabsf((float)text->points);
                text->step = text->remaining / 7;
                text->scale = 0.0f;
                text->y = 75;
                D_L18_00214508 = 0.0f;
                D_L18_00214500--;
                if (++D_L18_00214504.value >= 16) {
                    D_L18_00214504.value = 0;
                }
                break;
            }
        }
    }
}
