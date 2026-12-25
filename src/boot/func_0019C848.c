/* func_0019C848 -- 48 bytes.
 *
 * A function of the boot executable at 0x0019C848; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Puts a byte and two words into an argument block, hands it to the
 * debugger interface call as request 0x20 and returns the result.
 * The stack frame shows that the block is longer than the three words set
 * here, between five and eight words; the rest of it is left unset.
 */

typedef struct DebugRequest {
    int unk_00;       /* 0x00 */
    int unk_04;       /* 0x04 */
    int unk_08;       /* 0x08 */
    int unk_0C[5];    /* 0x0C, not set here; the exact length is unknown */
} DebugRequest;

extern int func_00191190(int cmd, void *arg);

int func_0019C848(unsigned char a, int b, int c) {
    DebugRequest request;

    request.unk_00 = a;
    request.unk_04 = b;
    request.unk_08 = c;
    return func_00191190(0x20, &request);
}
