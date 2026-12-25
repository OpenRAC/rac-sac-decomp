/* OperaTicketManager_AwardPoints__Fib -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Works out the points of an award, queues them for display and returns them.
 * The text formatted into the local buffer is never read.
 */

extern const char D_L18_0024B3F8[]; /* "%+i" */

extern int OperaTicketManager_CalculatePoints__Fib(int points, int scaleByVerse);
extern void OperaTicketManager_QueuePointsText__Fi(int points);
extern int sprintf(char *out, const char *format, ...);

int OperaTicketManager_AwardPoints__Fib(int points, int scaleByVerse)
{
    char text[32];

    points = OperaTicketManager_CalculatePoints__Fib(points, scaleByVerse);
    sprintf(text, D_L18_0024B3F8, points);
    OperaTicketManager_QueuePointsText__Fi(points);
    return points;
}
