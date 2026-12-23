/* SCRNMP_IGSAVE_Init__Fv -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the in-game save screen: empties the prompt queue and picks the first step,
 * which depends on whether an autosave slot was already chosen.
 */

extern int D_L01_002630F8;

extern void HUDPROMQ_FlushQue__Fv(void);
extern void HUDPROMQ_SetOkToShowFlag__Fb(int ok);
extern void MEMCARDCLIENT_SetSupressMemcardOperation__Fb(int suppress);
extern int MEMCARDCLIENT_IsAutoSaveSlotSet__Fv(void);

void SCRNMP_IGSAVE_Init__Fv(void)
{
    HUDPROMQ_FlushQue__Fv();
    HUDPROMQ_SetOkToShowFlag__Fb(1);
    MEMCARDCLIENT_SetSupressMemcardOperation__Fb(0);
    if (MEMCARDCLIENT_IsAutoSaveSlotSet__Fv()) {
        D_L01_002630F8 = 0;
    } else {
        D_L01_002630F8 = 3;
    }
}
