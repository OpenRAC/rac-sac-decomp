/* func_00182640 -- 28 bytes.
 *
 * A function of the boot executable at 0x00182640; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Replaces the eight bytes of stored system settings, which the settings
 * functions return on a development unit, by those of the caller.
 */

typedef struct {
    unsigned char bytes[8];
} StoredSettings;

extern StoredSettings D_001CDA00;

void func_00182640(const StoredSettings *settings)
{
    D_001CDA00 = *settings;
}
