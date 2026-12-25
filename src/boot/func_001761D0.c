/* func_001761D0 -- 32 bytes.
 *
 * A function of the boot executable at 0x001761D0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns the word at 0x38 of a module, or, when that is zero, the address of
 * the end of the module.
 */

struct snDllModule {
    unsigned char unknown_00[0x2C];
    unsigned int size;              /* 0x2C */
    struct snDllModule *next;       /* 0x30 */
    unsigned int relocations;       /* 0x34 */
    unsigned int unknown_38;        /* 0x38 */
};

unsigned int func_001761D0(struct snDllModule *module)
{
    if (module->unknown_38 == 0)
        return (unsigned int)module + module->size;
    return module->unknown_38;
}
