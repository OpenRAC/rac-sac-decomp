/* Call__Q214AglIRenderList8Callback -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the callback when its tag matches the current render target's tag
 * byte, then resets the cached blend and test state to -1.
 */

struct AglIRenderListCallback {
    void (*fn)(void *arg);      /* 0x00 */
    void *arg;                  /* 0x04 */
    int tag;                    /* 0x08 */
};

extern unsigned char *_12AglRenderMgr$s_pRenderTarget;
extern long long _18AglRenderStateBase$s_cachedBlend;
extern long long _18AglRenderStateBase$s_cachedTest;

void Call__Q214AglIRenderList8Callback(struct AglIRenderListCallback *self)
{
    if (self->fn) {
        if (_12AglRenderMgr$s_pRenderTarget[0x30] == self->tag) {
            self->fn(self->arg);
            _18AglRenderStateBase$s_cachedBlend = -1;
            _18AglRenderStateBase$s_cachedTest = -1;
        }
    }
}
