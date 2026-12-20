/* SCRN_NOSCREEN_SetCbs__FPFv_bPFv_vT1 -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores three callback pointers into the no-screen callback slots and
 * substitutes a default handler for each slot that was passed as null.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0C9308.c.
 */

extern void (*D_L01_00263698)(void);
extern void (*D_L01_0026369C)(void);
extern void (*D_L01_002636A0)(void);
extern void D_L01_000A04C8(void);
extern void D_L01_000A04D0(void);
extern void D_L01_000A04F0(void);

void SCRN_NOSCREEN_SetCbs__FPFv_bPFv_vT1(void (*first)(void), void (*second)(void), void (*third)(void))
{
    D_L01_00263698 = first;
    D_L01_0026369C = second;
    D_L01_002636A0 = third;
    if (first == 0)
        D_L01_00263698 = D_L01_000A04C8;
    if (second == 0)
        D_L01_0026369C = D_L01_000A04D0;
    if (third == 0)
        D_L01_002636A0 = D_L01_000A04F0;
}
