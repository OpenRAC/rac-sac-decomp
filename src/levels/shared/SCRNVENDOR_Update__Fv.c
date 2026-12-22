/* SCRNVENDOR_Update__Fv -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the vendor screen for its current state, then its moby.
 */

extern int L_265E48;
extern void F_0A70B0(void);
extern void F_0A7108(void);
extern void SCRNVENDOR_UpdateBrowseState__Fv(void);
extern void SCRNVENDOR_UpdateStateBuying__Fv(void);
extern void SCRNVENDOR_UpdateMoby__Fv(void);

void SCRNVENDOR_Update__Fv(void)
{
    switch (L_265E48) {
    case 1:
        F_0A70B0();
        break;
    case 4:
        SCRNVENDOR_UpdateBrowseState__Fv();
        break;
    case 5:
        SCRNVENDOR_UpdateStateBuying__Fv();
        break;
    case 3:
        F_0A7108();
        break;
    case 0:
    case 2:
        break;
    }
    SCRNVENDOR_UpdateMoby__Fv();
}
