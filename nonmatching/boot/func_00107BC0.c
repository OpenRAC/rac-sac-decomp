/* SCUS_976.23 0x00107BC0, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x00107BC0 (56 bytes linked). Recheck accesses and
 * their order before retrying.
 */

typedef struct Mat_00107BC0 Mat_00107BC0;

struct Mat_00107BC0 {
    float f[16];
};

extern void func_106E78(void *out, float value);
extern void func_1089A8(void *out, void *in, void *mat);

void func_00107BC0(float *m, float value)
{
    Mat_00107BC0 local;

    func_106E78(&local, value);
    func_1089A8(m, m, &local);
}
