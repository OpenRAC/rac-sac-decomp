extern int D_L01_262FB8;
extern int GAMEMAP_IsMapValid__Fv(void);

void SCRNMAINMENU_ResetCurrentSelectionToMap__Fv(void)
{
    if (GAMEMAP_IsMapValid__Fv() != 0)
        D_L01_262FB8 = 0;
}
