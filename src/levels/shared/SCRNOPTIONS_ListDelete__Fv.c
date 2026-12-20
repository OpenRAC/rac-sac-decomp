/* SCRNOPTIONS_ListDelete__Fv -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Saves the queued-autosave flag, clears it while the option list delete is
 * requested, restores the flag, and requests the list delete for the current
 * level's list.
 */

typedef struct GlobalVars {
    char pad_00[0x3C];
    unsigned int field_3C;
} GlobalVars;

extern GlobalVars *pGV;

extern int MEMCARDCLIENT_IsAutoSaveQueued__Fv(void);
extern void MEMCARDCLIENT_SetQueuedAutoSave__Fb(int queued);
extern int MEMCARDCLIENT_RequestListDelete__FUi(unsigned int arg);

void SCRNOPTIONS_ListDelete__Fv(void)
{
    int wasQueued = MEMCARDCLIENT_IsAutoSaveQueued__Fv();

    MEMCARDCLIENT_SetQueuedAutoSave__Fb(0);
    MEMCARDCLIENT_SetQueuedAutoSave__Fb(wasQueued);
    MEMCARDCLIENT_RequestListDelete__FUi(pGV->field_3C);
}
