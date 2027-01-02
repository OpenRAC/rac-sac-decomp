/* Alert_AddNotification__FP4MobyQ217AlertNotification4Type -- 172 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Tells Clank he was noticed, then shows a notification over the moby for 50
 * frames: its current entry if it has one, else the first free entry.
 */

typedef struct Moby Moby;

typedef struct AlertNotification {
    int timer;                   /* 0x00 */
    int type;                    /* 0x04 */
    Moby *moby;                  /* 0x08 */
} AlertNotification;

extern struct CLANK *g_pActivePlayer;
extern AlertNotification D_L01_003B1708[4];

extern void CLANK_NotifyAlerted__FP5CLANK(struct CLANK *clank);

void Alert_AddNotification__FP4MobyQ217AlertNotification4Type(Moby *moby, int type)
{
    int i;

    CLANK_NotifyAlerted__FP5CLANK(g_pActivePlayer);

    for (i = 0; i < 4; i++) {
        if (D_L01_003B1708[i].moby == moby) {
            D_L01_003B1708[i].timer = 50;
            D_L01_003B1708[i].type = type;
            return;
        }
    }
    for (i = 0; i < 4; i++) {
        if (D_L01_003B1708[i].moby == 0) {
            D_L01_003B1708[i].moby = moby;
            D_L01_003B1708[i].timer = 50;
            D_L01_003B1708[i].type = type;
            return;
        }
    }
}
