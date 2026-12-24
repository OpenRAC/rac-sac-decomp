/* func_00174F08 -- 88 bytes.
 *
 * A function of the boot executable at 0x00174F08; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Checks the header of a loadable module. Returns 0 when it is valid, 1 when
 * it does not start with the letters SNR, 2 when the digit after them is
 * neither 1 nor 2, and 4 when the module address does not have the alignment
 * the header asks for.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01E9AD00.c.
 */

struct snDllModule {
    union {
        unsigned int word;
        unsigned char bytes[4];
    } signature;
    char pad_04[0x24];
    unsigned int alignment; /* 0x28 */
};

int func_00174F08(struct snDllModule *module)
{
    if ((module->signature.word & 0xffffffu) != 0x524e53u)
        return 1;

    if (module->signature.bytes[3] == '1' || module->signature.bytes[3] == '2')
        return ((module->alignment - 1) & (unsigned int)module) ? 4 : 0;

    return 2;
}
