/* func_FE_0D36A0 -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the callback system of the disc library: hands the function number -1
 * to the callback thread if there is one, deletes the three command
 * semaphores and the callback one, and removes the handler of command 0x80000012 with interrupts disabled.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EC2708.c.
 */

extern int D_FE_0010AA54;
extern int D_FE_0010AA60;
extern int _sceCd_ncmd_semid;
extern int _sceCd_scmd_semid;
extern int _sceCd_rcmd_semid;
extern int sceCdCbfunc_num;
extern int SignalSema(int);
extern int DeleteSema(int);
extern int DIntr(void);
extern int EIntr(void);
extern void sceSifRemoveCmdHandler(unsigned int id);

void func_FE_0D36A0(void)
{
    int interrupts_enabled;

    if (D_FE_0010AA54 != 0) {
        /* A group of its own, as a statement macro leaves it: the store stays in front of the next load. */
        do {
            sceCdCbfunc_num = -1;
        } while (0);
        SignalSema(D_FE_0010AA60);
    }
    DeleteSema(_sceCd_ncmd_semid);
    DeleteSema(_sceCd_scmd_semid);
    DeleteSema(_sceCd_rcmd_semid);
    DeleteSema(D_FE_0010AA60);
    interrupts_enabled = DIntr();
    sceSifRemoveCmdHandler(0x80000012);
    if (interrupts_enabled)
        EIntr();
}
