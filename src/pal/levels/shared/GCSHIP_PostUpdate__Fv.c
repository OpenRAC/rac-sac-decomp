/* GCSHIP_PostUpdate__Fv -- 260 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Finishes the ship's frame: collision, moby matrix, damage blink, camera
 * target, state callback, weapons and animation.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct GCS_StateEntry {
    short delta;           /* 0x0 */
    short index;           /* 0x2 */
    void (*func)(void *self); /* 0x4 */
} GCS_StateEntry;

typedef struct GCSHIP_State {
    const GCS_StateEntry *vtbl; /* 0x0 */
} GCSHIP_State;

typedef struct GCSHIP {
    void *moby;          /* 0x000 */
    char pad_004[0x64];
    GCSHIP_State *state; /* 0x068 */
    char pad_06C[0x18];
    VEC3 target;         /* 0x084 */
    char pad_090[0xC];
    MATRIX43 matrix;     /* 0x09C */
    char pad_0CC[0x6C];
    float recovery;      /* 0x138 */
} GCSHIP;

extern GCSHIP g_gcship;
extern VEC3 D_L24_0025C880;
extern void GCSHIP_BodyCollide__Fv(void);
extern void MatrixMul__FP8MATRIX4321MatrixOpTranslateEnumPC8MATRIX43fff(MATRIX43 *out, int op,
                                                                        const MATRIX43 *m, float x, float y,
                                                                        float z);
extern void VEC_CopyMat__FP7MATRIX4PC8MATRIX43(void *out, const MATRIX43 *m);
extern void GCSHIP_UpdateDamageBlink__Fv(void);
extern void GCS_CAM_SetTarget__FPC4VEC3(const VEC3 *target);
extern void GCSHIP_WeaponPostMotionUpdate__Fv(void);
extern void GCSHIP_AnimPostUpdate__Fv(void);

static __inline__ void Negate(VEC3 *out, const VEC3 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

static __inline__ void Translate(MATRIX43 *out, const MATRIX43 *m, const VEC3 *offset)
{
    MatrixMul__FP8MATRIX4321MatrixOpTranslateEnumPC8MATRIX43fff(out, 0, m, offset->x, offset->y, offset->z);
}

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static __inline__ float StepUp(float value, float step, float limit)
{
    value += step;
    return *Min(&value, &limit);
}

void GCSHIP_PostUpdate__Fv(void)
{
    VEC3 offset;
    MATRIX43 matrix;

    GCSHIP_BodyCollide__Fv();
    Negate(&offset, &D_L24_0025C880);
    Translate(&matrix, &g_gcship.matrix, &offset);
    VEC_CopyMat__FP7MATRIX4PC8MATRIX43(g_gcship.moby, &matrix);
    GCSHIP_UpdateDamageBlink__Fv();
    GCS_CAM_SetTarget__FPC4VEC3(&g_gcship.target);
    g_gcship.state->vtbl[6].func((char *)g_gcship.state + g_gcship.state->vtbl[6].delta);
    GCSHIP_WeaponPostMotionUpdate__Fv();
    GCSHIP_AnimPostUpdate__Fv();
    g_gcship.recovery = StepUp(g_gcship.recovery, 5.0f * (1.0f / 25.0f), 1.0f);
}
