/* SanzHotSpotInit__Fv -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Installs the hot spot render callback on the effects render list, once.
 */

extern unsigned char D_L01_00256711;
extern const char D_L01_0029C050[];

extern void SanzHotSpotRenderCB__FPv(void *data);
extern void SetPreRenderCB__16AglRenderListMgrPCcPFPv_vPv20AglRenderTargetEType(const char *name,
                                                                                 void (*callback)(void *),
                                                                                 void *data, int target);

void SanzHotSpotInit__Fv(void)
{
    if (D_L01_00256711) {
        D_L01_00256711 = 0;
        SetPreRenderCB__16AglRenderListMgrPCcPFPv_vPv20AglRenderTargetEType(D_L01_0029C050,
                                                                            SanzHotSpotRenderCB__FPv, 0, 0);
    }
}
