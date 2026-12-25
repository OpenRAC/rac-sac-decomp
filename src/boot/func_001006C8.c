extern void func_00100340(void);
extern void func_00100990(void);
extern void func_00103848(void);

/* The caller, func_001003B0, passes both arguments of main. They are unused here. */
int func_001006C8(int argc, char **argv)
{
    (void)argc;
    (void)argv;
    func_00100340();
    func_00100990();
    func_00103848();
    return 1;
}
