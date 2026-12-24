/* func_L01_013C10 -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the camera's look-from point from its stored basis, its focus and
 * the three current orbit values.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MATRIX3 {
    float m[9];
} MATRIX3;

typedef struct CameraState {
    char pad_000[0x30];
    VEC3 position;                  /* 0x030 */
    char pad_03C[0x290];
    MATRIX3 orbitBasis;             /* 0x2CC */
    VEC3 orbitCenter;               /* 0x2F0 */
    char pad_2FC[0x10];
    float field_30C;                /* 0x30C */
    char pad_310[8];
    float field_318;                /* 0x318 */
    char pad_31C[8];
    float field_324;                /* 0x324 */
} CameraState;

extern CameraState D_L01_002D5BA0;
extern void func_L01_00B0A0(VEC3 *out, const MATRIX3 *m, const VEC3 *in, float a, float b, float c);

void func_L01_013C10(void)
{
    func_L01_00B0A0(&D_L01_002D5BA0.position, &D_L01_002D5BA0.orbitBasis, &D_L01_002D5BA0.orbitCenter,
                    D_L01_002D5BA0.field_30C, D_L01_002D5BA0.field_318, D_L01_002D5BA0.field_324);
}
