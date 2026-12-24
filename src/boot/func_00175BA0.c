/* func_00175BA0 -- 232 bytes.
 *
 * A function of the boot executable at 0x00175BA0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Enters a loaded module in the registry of the debugger library. It uses the
 * first record without a module, or a new record at the end, and stores the
 * identifier, the module address and a check word made from both. A new record
 * also updates the count and its check word. Returns the index, or -1 when
 * 1024 records are in use.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01E9B998.c.
 */

struct snDllModule;

struct snDllLoadRecord {
    unsigned int id;
    struct snDllModule *module;
    unsigned int check;
};

struct snDllRegistry {
    unsigned int count;
    unsigned int count_check;
    struct snDllLoadRecord records[1024];
};

extern struct snDllRegistry D_001CA7D0;

int func_00175BA0(unsigned int id, struct snDllModule *module)
{
    unsigned int i;

    for (i = 0; i < D_001CA7D0.count; i++) {
        if (D_001CA7D0.records[i].module == 0) {
            D_001CA7D0.records[i].id = id;
            D_001CA7D0.records[i].module = module;
            D_001CA7D0.records[i].check = id ^ (unsigned int)module ^ 0x31415926;
            return i;
        }
    }
    if (D_001CA7D0.count == 1024)
        return -1;
    i = D_001CA7D0.count++;
    D_001CA7D0.records[i].id = id;
    D_001CA7D0.records[i].module = module;
    D_001CA7D0.records[i].check = id ^ (unsigned int)module ^ 0x31415926;
    D_001CA7D0.count_check = D_001CA7D0.count ^ 0x31415926;
    return i;
}
