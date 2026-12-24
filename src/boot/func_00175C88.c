/* func_00175C88 -- 88 bytes.
 *
 * A function of the boot executable at 0x00175C88; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Removes a loaded module from the registry of the debugger library: the first
 * record that holds the module address is cleared. Returns its index, or -1
 * when the module is not in the registry.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01E9BA80.c.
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

int func_00175C88(struct snDllModule *module)
{
    unsigned int i;

    for (i = 0; i < D_001CA7D0.count; i++) {
        if (D_001CA7D0.records[i].module == module) {
            D_001CA7D0.records[i].id = 0;
            D_001CA7D0.records[i].module = 0;
            D_001CA7D0.records[i].check = 0;
            return i;
        }
    }
    return -1;
}
