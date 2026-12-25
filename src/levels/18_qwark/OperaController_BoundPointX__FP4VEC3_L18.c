/* OperaController_BoundPointX__FP4VEC3 -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps a point between the slanted left and right edges of the opera stage.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct CurvePoint {
    VEC3 pos;                       /* 0x00 */
    float unk_0C;                   /* 0x0C */
} CurvePoint;

typedef struct Curve {
    int unk_00;                     /* 0x00 */
    CurvePoint *points;             /* 0x04 */
    char pad_08[0xC];
    unsigned short count;           /* 0x14 */
} Curve;

typedef struct StageParams {
    char pad_00[8];
    Curve *right;                   /* 0x08 */
    Curve *left;                    /* 0x0C */
    Curve *front;                   /* 0x10 */
} StageParams;

typedef struct StageState {
    float rightRate;                /* 0x00, 1 / length of the right edge */
    float leftRate;                 /* 0x04 */
} StageState;

typedef struct Moby {
    char pad_00[0x54];
    StageParams *params;            /* 0x54 */
    StageState *state;              /* 0x58 */
} Moby;

typedef struct OperaController {
    char pad_00[0xC];
    Moby *moby;                     /* 0x0C */
} OperaController;

extern OperaController *D_L18_00214200;

static __inline__ float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

void OperaController_BoundPointX__FP4VEC3(VEC3 *point)
{
    StageParams *params = D_L18_00214200->moby->params;
    StageState *state = D_L18_00214200->moby->state;
    CurvePoint *right = params->right->points;
    Curve *left = params->left;
    float limit;

    if (point->x > right[0].pos.x) {
        limit = Lerp(right[1].pos.x, right[0].pos.x, (point->z - right[1].pos.z) * state->rightRate);
        if (point->x > limit) {
            point->x = limit;
        }
    } else if (point->x < left->points[1].pos.x) {
        CurvePoint *points = left->points;

        limit = Lerp(points[0].pos.x, points[1].pos.x, (point->z - points[0].pos.z) * state->leftRate);
        if (point->x < limit) {
            point->x = limit;
        }
    }
}
