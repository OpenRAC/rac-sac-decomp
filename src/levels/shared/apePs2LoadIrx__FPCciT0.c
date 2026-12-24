/* apePs2LoadIrx__FPCciT0 -- 432 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads and starts an IOP module once, trying again until it succeeds, and records
 * it in the list of loaded modules.
 *
 * The retail code itself tests the failed result twice, before the message and at the
 * end of the loop.
 */

typedef struct IrxModuleList {
    unsigned int hashes[16];    /* 0x00 */
    int ids[16];                /* 0x40 */
    unsigned char count;        /* 0x80 */
} IrxModuleList;

extern IrxModuleList D_FE_00248400;
extern unsigned long long D_FE_00226958;
extern const char *MakeDeviceName__10ApePs2FilePCc(const char *name);
extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern int sceSifLoadStartModule(const char *path, int argSize, const char *args, int *result);
extern int printf(const char *fmt, ...);

int apePs2LoadIrx__FPCciT0(const char *name, int argSize, const char *args)
{
    int result;
    const char *path;
    unsigned int hash;
    unsigned int i;
    int id;

    if (D_FE_00226958 & (1LL << 33))
        return 0;

    path = MakeDeviceName__10ApePs2FilePCc(name);
    hash = GenerateHash32__7ApeHashPCc(path);
    for (i = 0; i < D_FE_00248400.count; i++) {
        if (D_FE_00248400.hashes[i] == hash)
            return 0;
    }

    do {
        id = sceSifLoadStartModule(path, argSize, args, &result);
        if (id < 0) {
            printf("LoadIrx Failed: %s, ", path);
            if (id == -0x10000)
                printf("Binding to the IOP module failed\n");
            else if (id == -0x10001)
                printf("RPC to the IOP failed\n");
            else if (id == -0x10004)
                printf("The IOP module version does not match\n");
            else
                printf("IOP Error: 0x%x\n", id);
        }
    } while (id < 0);

    D_FE_00248400.ids[D_FE_00248400.count] = id;
    D_FE_00248400.hashes[D_FE_00248400.count] = hash;
    D_FE_00248400.count++;
    return 1;
}
