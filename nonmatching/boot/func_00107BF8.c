/* SCUS_976.23 0x00107BF8, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x00107BF8 (56 bytes linked). Recheck accesses and
 * their order before retrying.
 */

typedef struct Mat_00107BF8 Mat_00107BF8;

struct Mat_00107BF8 {
    float f[16];
};

extern void func_106BD8(void *out, float a, float b, float c, float d);
extern void func_1089A8(void *out, void *in, void *mat);

void func_00107BF8(float *m, float a, float b, float c, float d)
{
    Mat_00107BF8 local;

    func_106BD8(&local, a, b, c, d);
    func_1089A8(m, m, &local);
}
