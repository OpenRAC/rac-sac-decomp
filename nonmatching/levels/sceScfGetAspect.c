/* sceScfGetAspect -- 64 bytes. FE.REL 0x0D4B88 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x16; 2 of 16 words differ.
 * Only the two words that load the page base and the byte differ: retail
 * loads the page base into one register and the byte into a different
 * destination register, while the attempt reuses a single register for both
 * the base and the loaded byte. Mismatch class: register allocation.
 *
 * Returns the aspect setting: if a preliminary check is nonzero it returns
 * a stored byte, otherwise it reads the OSD configuration and returns bits
 * 1 and 2.
 *
 * Reopen with the stored byte read through an explicit pointer or an extra
 * temporary, or with the branches swapped so the load is emitted in a
 * different position, to force a separate base register.
 */
typedef unsigned char u8;

extern int func_FE_0D4AC8(void);
extern void GetOsdConfigParam(unsigned int *config);
extern u8 D_FE_0010C60A;

int sceScfGetAspect(void) {
    unsigned int config;
    int aspect;

    if (func_FE_0D4AC8()) {
        aspect = D_FE_0010C60A;
    } else {
        GetOsdConfigParam(&config);
        aspect = (config >> 1) & 3;
    }
    return aspect;
}
