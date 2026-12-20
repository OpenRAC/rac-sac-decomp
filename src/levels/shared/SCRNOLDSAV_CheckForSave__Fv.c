/* SCRNOLDSAV_CheckForSave__Fv -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Saves the queued-autosave flag, clears it while the old-save check request
 * is issued, restores the flag, and requests the list save for the current
 * level. Then it sets the screen state to 2.
 */

typedef struct GlobalVars {
    char pad_00[0x3C];
    unsigned int field_3C;
} GlobalVars;

extern GlobalVars *pGV;
extern int G_levelId;
extern int D_L01_00263694;

extern int MEMCARDCLIENT_IsAutoSaveQueued__Fv(void);
extern void MEMCARDCLIENT_SetQueuedAutoSave__Fb(int queued);
extern void MEMCARDCLIENT_RequestListSave__FiUi(int levelId, unsigned int arg);

void SCRNOLDSAV_CheckForSave__Fv(void)
{
    int wasQueued = MEMCARDCLIENT_IsAutoSaveQueued__Fv();

    MEMCARDCLIENT_SetQueuedAutoSave__Fb(0);
    MEMCARDCLIENT_SetQueuedAutoSave__Fb(wasQueued);
    MEMCARDCLIENT_RequestListSave__FiUi(G_levelId, pGV->field_3C);
    D_L01_00263694 = 2;
}
