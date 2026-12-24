/* LEVEL_GetContinuePoint__FP7MATRIX4PUiPUc -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the stored continue point: its matrix, its value and its byte, each only
 * when the caller asked for it. Returns 0 when no continue point is stored.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_018F38.c.
 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    VEC4 row[4];
} MATRIX4;

typedef struct {
    MATRIX4 matrix;         /* 0x00 */
    unsigned int field_40;  /* 0x40 */
    unsigned char field_44; /* 0x44 */
    unsigned char valid;    /* 0x45 */
} ContinuePoint;

typedef struct {
    char pad_00[0xF710];
    ContinuePoint continuePoint; /* 0xF710 */
} GlobalVars;

extern GlobalVars *pGV;

int LEVEL_GetContinuePoint__FP7MATRIX4PUiPUc(MATRIX4 *matrix, unsigned int *value, unsigned char *flag)
{
    ContinuePoint *point = &pGV->continuePoint;

    if (point->valid == 0) {
        return 0;
    }
    if (matrix != 0) {
        *matrix = point->matrix;
    }
    if (value != 0) {
        *value = point->field_40;
    }
    if (flag != 0) {
        *flag = point->field_44;
    }
    return 1;
}
