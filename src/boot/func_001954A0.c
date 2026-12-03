/* Adapted from OpenRAC/rac4-decomp 0860662c5e1c, src/core/0012AA70.c.
 * Preserve the upstream notices accompanying the C source. */

typedef unsigned int u32;
typedef int s32;

/* cflags: @ee29 -O2 -G0 */
extern s32 func_00194BF8(void *client, s32 command, u32 mode,
                         const void *send, s32 sendSize,
                         void *receive, s32 receiveSize,
                         void (*complete)(void *), void *argument);
extern s32 func_00191DD8(s32 microseconds);

s32 func_001954A0(void *client, s32 command, u32 mode, const void *send, s32 sendSize, void *receive, s32 receiveSize, void (*complete)(void *), void *argument, s32 failFast)
{
    s32 failed = 0;
    s32 delay = 1;
    s32 attempt = 0;

    do {
        failed = (u32)func_00194BF8(client, command, mode, send, sendSize,
                                    receive, receiveSize, complete, argument) >>
                 31;
        if (!failed || failFast) {
            break;
        }
        func_00191DD8(delay * 1000);
        if (delay < 127) {
            delay *= 2;
        }
        attempt++;
    } while (attempt < 101);
    return failed;
}
