/* OperaTicketManager_QueuePointsText__Fi -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds a number of points to the ring of sixteen texts waiting to be shown, unless
 * the ring is full.
 */

extern unsigned int D_L18_00214500; /* queued texts */
extern unsigned int D_L18_00214504; /* first queued text */
extern int D_L18_0034D708[16];

void OperaTicketManager_QueuePointsText__Fi(int points)
{
    if (D_L18_00214500 < 16) {
        unsigned int slot = D_L18_00214504 + D_L18_00214500;

        D_L18_00214500++;
        if (slot >= 16) {
            slot -= 16;
        }
        D_L18_0034D708[slot] = points;
    }
}
