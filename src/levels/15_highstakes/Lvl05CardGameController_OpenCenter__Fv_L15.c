/* Lvl05CardGameController_OpenCenter__Fv -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the pieces of the table's centre one step towards the open position, each about
 * its own origin. Returns true once the centre is open.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX4 {
    float values[12];
    VEC3 pos;           /* 0x30 */
    float w;
} MATRIX4;

typedef struct CardGameVars {
    char pad_00[0x68];
    float centerAngle;  /* 0x68 */
} CardGameVars;

typedef struct Moby Moby;

typedef struct CardGameParams {
    char pad_00[0x20];
    Moby *centerPieces[5]; /* 0x20 */
} CardGameParams;

struct Moby {
    MATRIX4 matrix;
    char pad_40[0x14];
    CardGameParams *params; /* 0x54 */
    CardGameVars *vars;     /* 0x58 */
};

extern Moby *D_L15_0025A1F4;

extern void VEC_ConstructRotYMat4__FP7MATRIX4f(MATRIX4 *rotation, float angle);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(MATRIX4 *out, const MATRIX4 *a, const MATRIX4 *b);

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int Lvl05CardGameController_OpenCenter__Fv(void)
{
    CardGameParams *params = D_L15_0025A1F4->params;
    CardGameVars *vars = D_L15_0025A1F4->vars;
    MATRIX4 rotation;
    VEC3 pos;
    int i;

    vars->centerAngle += -0.1f;
    VEC_ConstructRotYMat4__FP7MATRIX4f(&rotation, -0.1f);
    for (i = 0; i < 5; i++) {
        if (params->centerPieces[i] != 0) {
            CopyVector(&pos, &params->centerPieces[i]->matrix.pos);
            VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&params->centerPieces[i]->matrix,
                                                        &params->centerPieces[i]->matrix, &rotation);
            CopyVector(&params->centerPieces[i]->matrix.pos, &pos);
        }
    }
    return vars->centerAngle <= -2.0f;
}
