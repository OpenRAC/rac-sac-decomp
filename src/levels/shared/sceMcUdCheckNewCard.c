/* sceMcUdCheckNewCard -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends request 0x35 to the memory card server and returns its result, or
 * -0x5B when the call fails.
 */

extern int D_FE_002522C0[];
extern int D_FE_00252340[];
extern int D_FE_00253880;
extern const char D_FE_0013EE78[];
extern void func_FE_0D15C8();
extern int scePrintf(const char *, ...);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void (*)(), void *);

int sceMcUdCheckNewCard(void)
{
    if (sceSifCallRpc(D_FE_002522C0, 0x35, 0, D_FE_00252340, 0x30, &D_FE_00253880, 4, func_FE_0D15C8, 0) != 0) {
        scePrintf(D_FE_0013EE78);
        return -0x5B;
    }
    return D_FE_00253880;
}
