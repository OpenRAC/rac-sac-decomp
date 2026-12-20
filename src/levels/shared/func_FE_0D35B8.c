/* func_FE_0D35B8 -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EC2620.c (commit 3470a58cb).
 */

/*
 * The boot linker names the entry cmd_sem_init. A missing command semaphore
 * triggers all four creations, including when an earlier creation fails.
 */
struct SemaParam {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    unsigned int attr;
    unsigned int option;
};

extern volatile int _sceCd_ncmd_semid;
extern volatile int _sceCd_scmd_semid;
extern volatile int _sceCd_rcmd_semid;
extern volatile int D_FE_0010AA60;
extern volatile int _sceCd_c_cb_sem;
extern const char D_FE_0013EEF0[];
extern const char D_FE_0013EF00[];
extern const char D_FE_0013EF10[];
extern const char D_FE_0013EF20[];
extern int CreateSema(struct SemaParam *parameters);

void func_FE_0D35B8(void)
{
    struct SemaParam parameters;

    if (_sceCd_ncmd_semid == -1 || _sceCd_scmd_semid == -1 || _sceCd_rcmd_semid == -1) {
        parameters.init_count = 1;
        parameters.option = (unsigned int)D_FE_0013EEF0;
        parameters.max_count = 1;
        _sceCd_ncmd_semid = CreateSema(&parameters);

        parameters.option = (unsigned int)D_FE_0013EF00;
        _sceCd_scmd_semid = CreateSema(&parameters);

        parameters.option = (unsigned int)D_FE_0013EF10;
        _sceCd_rcmd_semid = CreateSema(&parameters);

        parameters.option = (unsigned int)D_FE_0013EF20;
        parameters.init_count = 0;
        D_FE_0010AA60 = CreateSema(&parameters);
        _sceCd_c_cb_sem = 0;
    }
}
