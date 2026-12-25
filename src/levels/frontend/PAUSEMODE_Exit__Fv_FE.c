/* PAUSEMODE_Exit__Fv -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leaves the front end's pause mode: runs two of the pause-mode update steps,
 * the first of which is empty, clears two pause-mode values and restores the
 * control context between them.
 */

typedef struct {
    unsigned int entryScreen;   /* 0x00 */
    int unk_04;                 /* 0x04 */
} PauseModeData;

extern int D_FE_000FB69C;
extern PauseModeData g_PauseModeData;

extern void func_FE_037A20(void);
extern void func_FE_037968(void);
extern void PAUSEMODE_UndoControlContextChackery__Fv(void);

void PAUSEMODE_Exit__Fv(void)
{
    func_FE_037A20();
    func_FE_037968();
    D_FE_000FB69C = 0;
    PAUSEMODE_UndoControlContextChackery__Fv();
    g_PauseModeData.unk_04 = 0;
}
