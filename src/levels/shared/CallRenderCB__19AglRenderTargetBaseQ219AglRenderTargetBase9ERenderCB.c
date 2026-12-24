/* CallRenderCB__19AglRenderTargetBaseQ219AglRenderTargetBase9ERenderCB -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Calls one of the two render callbacks of the target with its context, if it
 * is set.
 */

typedef struct AglRenderTargetBase {
    char pad_00[0xE8];
    void (*callback[2])(void *context); /* 0xE8 */
    void *context[2];                   /* 0xF0 */
} AglRenderTargetBase;

void CallRenderCB__19AglRenderTargetBaseQ219AglRenderTargetBase9ERenderCB(AglRenderTargetBase *self, int which)
{
    if (self->callback[which]) {
        self->callback[which](self->context[which]);
    }
}
