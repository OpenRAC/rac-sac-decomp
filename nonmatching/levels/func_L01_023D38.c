/* func_L01_023D38 -- 56 bytes. LEVEL1.REL 0x023D38 (30 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x1A; 2 of 14 words differ.
 * Instruction order and operands are the same except that the attempt loads
 * the high half of the globals pointer's address into one temporary
 * register where retail uses another. Mismatch class: register allocation.
 *
 * Initialises the UMD and MCPI subsystems, then initialises the global
 * variables block located at an offset inside the memory-card globals
 * structure.
 *
 * Reopen with the globals pointer declared as a typed struct pointer (so
 * the offset is a member address rather than a cast byte offset), or with a
 * sibling function that uses the same global to show how the original
 * declared it.
 */
extern void UMD_Init__Fv(void);
extern void MCPI_Init__Fv(void);
extern void GLOBALVARS_Init__FP15tGLOBALVARS_ALLb(void *globals, int flag);
extern void *g_pMcpGlobals;

void func_L01_023D38(void)
{
    UMD_Init__Fv();
    MCPI_Init__Fv();
    GLOBALVARS_Init__FP15tGLOBALVARS_ALLb((char *)g_pMcpGlobals + 0x3E0, 0);
}
