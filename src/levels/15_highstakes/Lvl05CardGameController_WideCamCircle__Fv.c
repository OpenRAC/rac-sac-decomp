/* Lvl05CardGameController_WideCamCircle__Fv -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the wide camera one step on its circle around the table: turns it, pushes it along
 * its old heading and lowers it a little.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;             /* 0x00 */
    VEC4 up;                /* 0x10 */
    VEC4 forward;           /* 0x20 */
    VEC4 pos;               /* 0x30 */
} MATRIX4;

typedef struct CardGameParams {
    char pad_00[0x38];
    MATRIX4 *wideCam;       /* 0x38 */
} CardGameParams;

typedef struct Moby {
    char pad_00[0x54];
    CardGameParams *params; /* 0x54 */
} Moby;

typedef struct HEADING {
    float x, z;
} HEADING;

extern Moby *D_L15_0025A1F4;
extern const VEC3 G_UpVector;

extern void VEC_rotateMatrix4AroundY__FP7MATRIX4f(MATRIX4 *matrix, float angle);

static __inline__ void GetHeading(HEADING *out, const VEC4 *in)
{
    out->x = in->x;
    out->z = in->z;
}

static __inline__ void AddScaledHeading(VEC4 *out, const HEADING *heading, float scale)
{
    out->x += heading->x * scale;
    out->z += heading->z * scale;
}

static __inline__ void AddScaled(VEC4 *out, const VEC3 *direction, float scale)
{
    out->x += direction->x * scale;
    out->y += direction->y * scale;
    out->z += direction->z * scale;
}

static __inline__ void ResetW(MATRIX4 *matrix)
{
    matrix->right.w = 0.0f;
    matrix->up.w = 0.0f;
    matrix->forward.w = 0.0f;
    matrix->pos.w = 1.0f;
}

void Lvl05CardGameController_WideCamCircle__Fv(void)
{
    CardGameParams *params = D_L15_0025A1F4->params;
    HEADING heading;

    GetHeading(&heading, &params->wideCam->forward);
    VEC_rotateMatrix4AroundY__FP7MATRIX4f(params->wideCam, 0.020943951f);
    AddScaledHeading(&params->wideCam->pos, &heading, 0.0104f);
    AddScaled(&params->wideCam->pos, &G_UpVector, -0.00333f);
    ResetW(params->wideCam);
}
