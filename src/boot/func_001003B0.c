/* func_001003B0 -- 268 bytes.
 *
 * A function of the boot executable at 0x001003B0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Main function of the boot program. Runs the static constructors, starts the
 * module system, the I/O processor, the graphics hardware and the sound
 * library, clears the program state and lowers the priority of the main
 * thread. Then it updates the program once per loop until the run flag is
 * cleared or the state asks for the end, shuts down and returns 0.
 * func_00100B58, func_00100B60 and func_00100B68 are empty functions; the
 * executable calls them all the same. The two arguments are passed on to
 * func_001006C8, which does not read them.
 */

typedef struct {
    char pad_00[0x10];
    int thread;                 /* 0x10 */
    char pad_14[0x18];
    int quit;                   /* 0x2C */
} State;

typedef struct {
    void *memory;               /* 0x00 */
    void *system;               /* 0x04 */
} Sound;

extern State D_00206320;
extern int D_0019EF1C;
extern Sound D_002223C0;
extern const char D_001FAC00[];

extern void func_00113F30(void);
extern int func_00175CE0(int *result);
extern int func_00186368(const char *format, ...);
extern int func_00100A58(void);
extern void func_00100B58(void);
extern void func_00100B60(void);
extern void func_00100B68(void);
extern void func_00100FC0(void);
extern int func_00100350(void);
extern void func_001004C0(int value);
extern int func_00113B68(void **system, void **memory);
extern int func_00190BF0(int thread, int priority);
extern int func_001006C8(int argc, char **argv);
extern void func_001038A8(void);
extern void func_00100380(void);
extern void func_00113C28(void **system, void **memory);

int func_001003B0(int argc, char **argv)
{
    func_00113F30();
    if (func_00175CE0(0) != 0)
        func_00186368(D_001FAC00);
    func_00100A58();
    func_00100B58();
    func_00100B60();
    func_00100B68();
    func_00100FC0();
    func_00100350();
    func_001004C0(0);
    func_00113B68(&D_002223C0.system, &D_002223C0.memory);
    func_00190BF0(D_00206320.thread, 41);
    if (func_001006C8(argc, argv) != 0) {
        while (D_0019EF1C != 0 && D_00206320.quit == 0)
            func_001038A8();
    }
    func_00100380();
    func_00113C28(&D_002223C0.system, &D_002223C0.memory);
    return 0;
}
