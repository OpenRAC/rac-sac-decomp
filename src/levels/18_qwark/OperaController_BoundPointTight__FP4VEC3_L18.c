/* OperaController_BoundPointTight__FP4VEC3 -- 264 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps a point on the opera stage: between its left and right edges, before the
 * back wall and behind the curve of the front edge.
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

extern void OperaController_BoundPointX__FP4VEC3(VEC3 *point);

/* Depth of the curve at x; the curve runs from high x to low x. */
static __inline__ float GetDepth(const Curve *curve, float x)
{
    float depth = 1000.0f;
    unsigned int i;

    for (i = 1; i < curve->count; i++) {
        if (x > curve->points[i].pos.x) {
            float t = (x - curve->points[i].pos.x) / (curve->points[i - 1].pos.x - curve->points[i].pos.x);

            depth = (curve->points[i - 1].pos.z - curve->points[i].pos.z) * t + curve->points[i].pos.z;
            break;
        }
    }
    return depth;
}

void OperaController_BoundPointTight__FP4VEC3(VEC3 *point)
{
    StageParams *params = D_L18_00214200->moby->params;
    Curve *front;

    OperaController_BoundPointX__FP4VEC3(point);
    front = params->front;
    if (point->z > 27.0f) {
        point->z = 27.0f;
    } else if (point->z < front->points[0].pos.z) {
        float depth = GetDepth(front, point->x);

        if (point->z < depth) {
            point->z = depth;
        }
    }
}
