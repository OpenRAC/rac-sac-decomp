/* HUDPROMQ_FlushQue__Fv -- 136 bytes. FE.REL 0x03B4B0 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x24; 1 of 34 words differ.
 * Only the call that constructs the mutex guard differs: it is an
 * unresolved external reference in the attempt, whereas retail binds it to
 * a local routine in the same module. All instructions otherwise match.
 * Mismatch class is relocation or symbol naming rather than code
 * generation.
 *
 * Flushes the HUD prompt queue under a mutex guard: if the queue holds
 * entries it resets it and returns 1, otherwise returns 0, releasing the
 * guard in both paths.
 *
 * Reopen when the mutex tracker constructor is available as a defined
 * symbol in this module (or its real signature and mangled name are known)
 * so the call binds locally.
 */
extern char *g_pMcpGlobals;
extern void __12MutexTracker(void *self, void *mutex);
extern void _$_12MutexTracker(void *self, int in_charge);
extern void Reset__t5Queue2Z14tHUDPROMQ_NODEUi8(void *queue);

int HUDPROMQ_FlushQue__Fv(void)
{
    unsigned char lock[16];
    char *queue;

    __12MutexTracker(lock, *(void **)(g_pMcpGlobals + 0x18000 + 0x4084));
    queue = g_pMcpGlobals + 0x1C018;
    if (*(int *)(queue + 0x60) != *(int *)(queue + 0x64)) {
        Reset__t5Queue2Z14tHUDPROMQ_NODEUi8(queue);
        _$_12MutexTracker(lock, 2);
        return 1;
    }
    _$_12MutexTracker(lock, 2);
    return 0;
}
