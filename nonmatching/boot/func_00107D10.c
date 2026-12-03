/* SCUS_976.23 0x00107D10, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x00107D10 (56 bytes linked). Recheck accesses and
 * their order before retrying.
 */

typedef struct Mat_00107D10 Mat_00107D10;

struct Mat_00107D10 {
    float f[12];
};

extern void func_106F08(void *out, float a, float b, float c, float d);
extern void func_1099B0(void *out, void *in, void *mat);

void func_00107D10(float *m, float a, float b, float c, float d)
{
    Mat_00107D10 local;

    func_106F08(&local, a, b, c, d);
    func_1099B0(m, m, &local);
}
