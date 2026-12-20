/* SCRNOPTIONS_ListLoad__Fv -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Saves the queued-autosave flag, clears it while the option list load is
 * requested, restores the flag, and requests the list load. Then it sets the
 * screen state to 1.
 *
 * Adapted from rac-sac-decomp src/levels/shared/SCRNOPTIONS_ListSave__Fv.c.
 */

typedef struct GlobalVars {
    char pad_00[0x3C];
    unsigned int field_3C;
} GlobalVars;

extern GlobalVars *pGV;
extern int D_L01_00263108;

extern int MEMCARDCLIENT_IsAutoSaveQueued__Fv(void);
extern void MEMCARDCLIENT_SetQueuedAutoSave__Fb(int queued);
extern void MEMCARDCLIENT_RequestListLoad__FUi(unsigned int arg);

void SCRNOPTIONS_ListLoad__Fv(void)
{
    int wasQueued = MEMCARDCLIENT_IsAutoSaveQueued__Fv();

    MEMCARDCLIENT_SetQueuedAutoSave__Fb(0);
    MEMCARDCLIENT_SetQueuedAutoSave__Fb(wasQueued);
    MEMCARDCLIENT_RequestListLoad__FUi(pGV->field_3C);
    D_L01_00263108 = 1;
}
