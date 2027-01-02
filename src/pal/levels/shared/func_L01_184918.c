/* func_L01_184918 -- 148 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Static initialisation of a small translation unit: a unit vector, a damping
 * factor and a signature.
 */

typedef struct Vec4 { float x, y, z, w; } Vec4;

extern double exp(double x);
extern int SIG_CalcCaseInsensitiveSignature__FPCc(const char *text);

extern Vec4 D_L01_003B5E18;
extern float D_L01_003B5E28;
extern unsigned int D_L01_003B5E2C;
extern const char D_L01_002B89A0[];

static __inline__ void Vec4_Init(Vec4 *v, float x, float y, float z, float w)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

void func_L01_184918(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize) {
        Vec4_Init(&D_L01_003B5E18, 0.0f, 0.0f, 0.0f, 1.0f);
        D_L01_003B5E28 = exp(-15.0f * (1.0f / 25.0f));
        D_L01_003B5E2C = SIG_CalcCaseInsensitiveSignature__FPCc(D_L01_002B89A0);
    }
}
