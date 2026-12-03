/* Flush rendering and wait for deferred destruction to finish. */

extern void _Flush__3Agl(void);
extern int Flush__25AglDeferredDestructionMgr(void);

void Flush__3Agl(void)
{
    _Flush__3Agl();
    while (!Flush__25AglDeferredDestructionMgr()) {
    }
}
