/* func_00143F60 -- 28 bytes.
 *
 * A function of the boot executable at 0x00143F60; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_001409D0 for the channel with the value 95 and returns its result.
 */

typedef struct Channel Channel;
extern int func_001409D0(Channel *self, int mode);

int func_00143F60(Channel *self)
{
    return func_001409D0(self, 95);
}
