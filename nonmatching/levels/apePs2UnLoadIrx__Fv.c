/* apePs2UnLoadIrx__Fv -- 180 bytes. FE.REL 0x0A82A0 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x40; 4 of 45 words differ.
 * All instructions match except that two loop-invariant values swap
 * registers: retail keeps the high half of the module-name string address
 * in one saved register and the table base pointer in the other, and the
 * attempt reverses them. The mismatch class is register allocation order of
 * loop invariants.
 *
 * Unloads the PS2 IOP modules recorded in a module table. It decrements the
 * stored count and, walking backward until the count wraps to 0xFF, stops
 * and unloads each recorded module, then returns 1.
 *
 * Reopen with the loop written without the local pointer to the id array
 * (indexing the global table directly) or with the string pointer held in a
 * local before the loop, which changes the order in which the compiler
 * allocates the invariants.
 */
struct Ps2IrxTable {
    char pad_00[0x40];
    int modId[16];              /* 0x40 */
    unsigned char count;        /* 0x80 */
};

extern struct Ps2IrxTable D_FE_00248400;
extern char D_FE_00130750[];
extern int sceSifStopModule(int modId, int argc, const char *argv, int *res);
extern int sceSifUnloadModule(int modId);

int apePs2UnLoadIrx__Fv(void)
{
    int ret;

    D_FE_00248400.count = D_FE_00248400.count - 1;
    if ((unsigned char)D_FE_00248400.count != 0xFF) {
        int *mods = D_FE_00248400.modId;
        int id;

        do {
            id = mods[D_FE_00248400.count];
            sceSifStopModule(id, 1, D_FE_00130750, &ret);
            sceSifUnloadModule(id);
            D_FE_00248400.count = D_FE_00248400.count - 1;
        } while ((unsigned char)D_FE_00248400.count != 0xFF);
    }
    return 1;
}
