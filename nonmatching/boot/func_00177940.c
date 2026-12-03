/* SCUS_976.23 0x00177940, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x00177958 (64 bytes linked). Recheck accesses and
 * their order before retrying.
 */

struct ObjectData {
    unsigned char fields[0x14];
};

extern const struct ObjectData D_0028AC78;

struct ObjectData *func_00177940(struct ObjectData *output)
{
    *output = D_0028AC78;
    return output;
}
