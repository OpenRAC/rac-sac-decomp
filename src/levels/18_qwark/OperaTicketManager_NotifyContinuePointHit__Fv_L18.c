/* OperaTicketManager_NotifyContinuePointHit__Fv -- 20 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 */

extern int g_ticketScore_L18_2144F8;
extern int g_ticketScoreAtContinue_L18_2144FC;

void OperaTicketManager_NotifyContinuePointHit__Fv(void)
{
    g_ticketScoreAtContinue_L18_2144FC = g_ticketScore_L18_2144F8;
}
