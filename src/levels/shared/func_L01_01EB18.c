/* func_L01_01EB18 -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the HUD's volatile-memory callback.
 */

extern void HUD_VolemCallback__FPv(void *userData);
extern int VOLMEM_CB_ARRAY_SetCB__FUiPFPv_v(unsigned int index, void (*cb)(void *));

void func_L01_01EB18(void)
{
    VOLMEM_CB_ARRAY_SetCB__FUiPFPv_v(1, HUD_VolemCallback__FPv);
}
