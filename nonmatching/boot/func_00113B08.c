/* SCUS_976.23 0x00113B08, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x00113B0A (60 bytes linked). Recheck accesses and
 * their order before retrying.
 */

struct Values {
    float x, y, z, w;
};

extern struct Values D_002864A0;

void func_00113B08(int enabled, unsigned short token)
{
    if (token == 0xFFFF && enabled != 0) {
        struct Values *value = &D_002864A0;

        D_002864A0.x = 0.0f;
        value->w = 1.0f;
        value->z = 0.0f;
        value->y = 0.0f;
    }
}
