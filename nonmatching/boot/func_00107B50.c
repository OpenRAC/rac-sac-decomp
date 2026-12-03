/* SCUS_976.23 0x00107B50, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x00107B50 (56 bytes linked). Recheck accesses and
 * their order before retrying.
 */

typedef struct Mat_00107B50 Mat_00107B50;

struct Mat_00107B50 {
    float f[16];
};

extern void func_106D58(void *out, float value);
extern void func_1089A8(void *out, void *in, void *mat);

void func_00107B50(float *m, float value)
{
    Mat_00107B50 local;

    func_106D58(&local, value);
    func_1089A8(m, m, &local);
}
