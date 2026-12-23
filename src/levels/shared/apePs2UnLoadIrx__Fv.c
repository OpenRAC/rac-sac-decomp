/* apePs2UnLoadIrx__Fv -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops and unloads every loaded IOP module, the last one first.
 */

typedef struct IrxModuleList {
    unsigned int hashes[16];    /* 0x00 */
    int ids[16];                /* 0x40 */
    unsigned char count;        /* 0x80 */
} IrxModuleList;

extern IrxModuleList D_FE_00248400;
extern const char D_FE_00130750[];
extern int sceSifStopModule(int id, int argSize, const char *args, int *result);
extern int sceSifUnloadModule(int id);

int apePs2UnLoadIrx__Fv(void)
{
    int result;

    while (D_FE_00248400.count-- != 0) {
        int id = D_FE_00248400.ids[D_FE_00248400.count];

        sceSifStopModule(id, 1, D_FE_00130750, &result);
        sceSifUnloadModule(id);
    }
    return 1;
}
