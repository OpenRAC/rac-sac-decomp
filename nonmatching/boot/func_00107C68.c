/* SCUS_976.23 0x00107C68, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x00107C68 (56 bytes linked). Recheck accesses and
 * their order before retrying.
 */

typedef struct Mat_00107C68 Mat_00107C68;

struct Mat_00107C68 {
    float f[12];
};

extern void func_1070E0(void *out, float value);
extern void func_1099B0(void *out, void *in, void *mat);

void func_00107C68(float *m, float value)
{
    Mat_00107C68 local;

    func_1070E0(&local, value);
    func_1099B0(m, m, &local);
}
