/* func_00103A40 -- 152 bytes.
 *
 * A function of the boot executable at 0x00103A40; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Leaves the running level: ends and deletes its thread, unloads its module,
 * writes back the caches, records the next level as the one to launch and
 * requests state 4. It stops with a message when the thread cannot be deleted
 * or the module cannot be unloaded.
 */

typedef struct {
    int unk_00;
    int level;                  /* 0x04 */
    int previous_level;         /* 0x08 */
    char pad_0C[0x0C];
    int level_state;            /* 0x18 */
    char pad_1C[0x14];
    int flags;                  /* 0x30 */
} Globals;

extern Globals D_00206320;
extern int D_001AAE78;                      /* level to launch */
extern int D_001AAE7C;                      /* thread */
extern struct snDllModule *D_001AAE5C;
extern const char D_001FB608[];             /* "Failed to delete thread" */
extern const char D_001FB620[];             /* "Failed to unload DLL" */
extern void func_001039E0(int value);
extern int func_00175EA8(struct snDllModule *module);
extern int func_00186368(const char *format, ...);
extern int func_00190B70(int thread);
extern int func_00190BB0(int thread);
extern void func_00190FE0(int mode);

void func_00103A40(void)
{
    func_00190BB0(D_001AAE7C);
    if (func_00190B70(D_001AAE7C) < 0) {
        func_00186368(D_001FB608);
        return;
    }
    D_001AAE7C = 0;
    if (func_00175EA8(D_001AAE5C) != 0) {
        func_00186368(D_001FB620);
        return;
    }
    func_00190FE0(0);
    func_00190FE0(2);
    D_001AAE78 = D_00206320.level;
    func_001039E0(4);
}
