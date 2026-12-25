/* func_001812D8 -- 112 bytes.
 *
 * A function of the boot executable at 0x001812D8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls function 53 of the memory card service, which the error text names a check
 * for a new card, and waits for its end; the command semaphore is not taken. Prints
 * the error and returns -91 when the call fails, otherwise returns the word in the
 * reply buffer.
 */

typedef struct {
    unsigned char reserved_00[0x24];
    int is_initialized;
} MemoryCardRpcClient;

extern MemoryCardRpcClient D_0028ACC0;
extern int D_0028AD40[];
extern int D_0028C280[];
extern int func_00193810(const char *, ...);
extern int func_00194BF8(void *, int, int, void *, int, void *, int, void *, void *);
extern void func_00180868(void);

int func_001812D8(void)
{
    if (func_00194BF8(&D_0028ACC0, 0x35, 0, D_0028AD40, 0x30, D_0028C280, 4,
                      (void *)func_00180868, 0) != 0) {
        func_00193810("sceMcUdCheckNewCard RPC faild\n");
        return -0x5B;
    }
    return D_0028C280[0];
}
