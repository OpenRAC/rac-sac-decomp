struct DrawObjManager;
extern struct DrawObjManager *D_L01_255204;
extern void ClearStreamTxtTable__14DrawObjManagerUi(struct DrawObjManager *manager, unsigned int table);

void SCRNVENDOR_ReleaseItemGeoInst__Fv(void)
{
    ClearStreamTxtTable__14DrawObjManagerUi(D_L01_255204, 0);
}
