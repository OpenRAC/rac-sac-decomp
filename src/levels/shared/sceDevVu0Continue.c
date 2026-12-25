/* sceDevVu0Continue -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Restarts a stopped VU0 at its current program counter and returns 1;
 * returns 0 when VU0 is idle or in any other state.
 */

extern int func_FE_0C8890(void);
extern unsigned int sceDevVu0GetTpc(void);
extern void sceDevVu0Exec(unsigned int addr);

int sceDevVu0Continue(void)
{
    int restarted = 0;
    int status = func_FE_0C8890();

    if (status < 4) {
        if (status > 0) {
            restarted = 1;
            sceDevVu0Exec(sceDevVu0GetTpc());
        }
    }
    return restarted;
}
