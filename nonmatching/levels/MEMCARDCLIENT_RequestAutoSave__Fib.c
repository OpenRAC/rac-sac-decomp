/* MEMCARDCLIENT_RequestAutoSave__Fib -- 104 bytes. FE.REL 0x066B70 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x1E; 2 of 26 words differ.
 * Register allocation only. The 0x20 constant used for the request compare
 * is held in $v0 in the attempt and in $v1 in retail. The compare branch
 * differs only by that register. The rest of the body matches.
 *
 * Compresses the current fog, then requests a memory card auto-save through
 * the singleton card manager. It refuses when the request code is 0x20 or
 * when global flag 0x4A is set, and returns whether the manager accepted
 * it.
 *
 * Reopen with the two refusal tests merged into one condition using logical
 * or, or with the flag test placed before the constant compare. Either
 * would change when the constant is live and may shift it to $v1.
 */
extern void GAMEMAP_CompressCurrentFog__Fv(void);
extern int GLOBAL_GetFlag__FUiUc(unsigned int flag, unsigned char mask);
extern int LogicsStartMemCardAutoSave__14MemCardManagerb(void *manager, int save);
extern void *_14MemCardManager$s_singletonInstance;

int MEMCARDCLIENT_RequestAutoSave__Fib(int request, int save)
{
    GAMEMAP_CompressCurrentFog__Fv();
    if (request == 0x20)
        return 0;
    if (GLOBAL_GetFlag__FUiUc(0x4A, 0xFF) != 0)
        return 0;
    return LogicsStartMemCardAutoSave__14MemCardManagerb(_14MemCardManager$s_singletonInstance, save) != 0;
}
