/* WaitressTray_DrinkSpawn__FP4Mobyi -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns a drink at the given place of the tray and remembers it there.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct VEC3 {
    float x;                        /* 0x0 */
    float y;                        /* 0x4 */
    float z;                        /* 0x8 */
} VEC3;

typedef struct WaitressTrayState {
    struct Moby *drinks[4];         /* 0x00 */
} WaitressTrayState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    WaitressTrayState *state;       /* 0x58 */
} Moby;

extern const VEC3 D_L13_0025FA88[];

extern void VEC_MakeTranslateMat__FP7MATRIX4PC4VEC3(MATRIX4 *out, const VEC3 *offset);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(MATRIX4 *out, const MATRIX4 *a,
    const MATRIX4 *b);
extern Moby *Drink_Spawn__FPC7MATRIX4(const MATRIX4 *matrix);

void WaitressTray_DrinkSpawn__FP4Mobyi(Moby *moby, int index)
{
    MATRIX4 matrix;
    WaitressTrayState *state = moby->state;

    VEC_MakeTranslateMat__FP7MATRIX4PC4VEC3(&matrix, &D_L13_0025FA88[index]);
    VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&matrix, &matrix, &moby->matrix);
    matrix.row[0].w = 0.0f;
    matrix.row[1].w = 0.0f;
    matrix.row[2].w = 0.0f;
    matrix.row[3].w = 1.0f;
    state->drinks[index] = Drink_Spawn__FPC7MATRIX4(&matrix);
}
