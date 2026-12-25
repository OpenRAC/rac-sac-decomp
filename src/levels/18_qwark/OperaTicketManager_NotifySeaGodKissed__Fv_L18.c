/* OperaTicketManager_NotifySeaGodKissed__Fv -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Awards the points for kissing the sea god.
 * The result of the award call is not used.
 */

extern int D_L18_0024D214;

extern int OperaTicketManager_AwardPoints__Fib(int points, int scaleByVerse);

void OperaTicketManager_NotifySeaGodKissed__Fv(void)
{
    OperaTicketManager_AwardPoints__Fib(D_L18_0024D214, 1);
}
