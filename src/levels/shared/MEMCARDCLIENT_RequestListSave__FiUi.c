/* MEMCARDCLIENT_RequestListSave__FiUi -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Calls a helper and returns 0.
 */

extern void GLOBALVARS_TransferGameGadgetDataToMemcardData__Fv(void);

int MEMCARDCLIENT_RequestListSave__FiUi(int param1, unsigned int param2)
{
    GLOBALVARS_TransferGameGadgetDataToMemcardData__Fv();
    return 0;
}
