/* ChangeSubstate__22Lvl07Camera_SuspiciousUi -- 380 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a step of the suspicious behaviour: going to a point beside the place
 * that raised the alert, or stopping there to look around. The result of
 * setting the target is not used.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct AlertData {
    char pad_00[0x8];
    VEC2 point;             /* 0x08 */
} AlertData;

typedef struct CameraParams {
    char pad_00[0x8];
    int field_08;           /* 0x08 */
    int field_0C;           /* 0x0C */
    char pad_10[0xC];
    float field_1C;         /* 0x1C */
    float field_20;         /* 0x20 */
    float field_24;         /* 0x24 */
    char pad_28[0x10];
    struct Moby *bottom;    /* 0x38 */
} CameraParams;

typedef struct StateData {
    unsigned int substate;  /* 0x00 */
} StateData;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;               /* 0x30 */
    char pad_3C[0x9];
    unsigned char mode;     /* 0x45 */
    char pad_46[0xE];
    CameraParams *params;   /* 0x54 */
} Moby;

typedef struct StateOwner {
    char pad_00[0xC];
    StateData *data;        /* 0x0C */
    Moby *moby;             /* 0x10 */
} StateOwner;

typedef struct State {
    int field_00;
    StateOwner *owner;      /* 0x04 */
} State;

extern float sqrtf(float x);
extern AlertData *Lvl07CameraBottom_GetAlertData__FP4Moby(Moby *moby);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(CameraParams *navigate, const VEC3 *pos, int now);

static __inline__ void SubtractXZ(VEC3 *out, const VEC2 *a, const VEC2 *b)
{
    out->x = a->x - b->x;
    out->z = a->y - b->y;
    out->y = 0.0f;
}

static __inline__ void AddXZ(VEC3 *v, const VEC2 *a)
{
    v->x += a->x;
    v->z += a->y;
}

static __inline__ void SetLengthXZ(VEC3 *v, float length)
{
    float square = v->x * v->x + v->z * v->z;
    float scale;

    if (square < 9.5367431640625e-07f) {
        return;
    }
    scale = length / sqrtf(square);
    v->x = scale * v->x;
    v->z = scale * v->z;
}

void ChangeSubstate__22Lvl07Camera_SuspiciousUi(State *self, unsigned int substate)
{
    Moby *moby = self->owner->moby;
    StateData *data = self->owner->data;
    CameraParams *params = moby->params;
    AlertData *alert = Lvl07CameraBottom_GetAlertData__FP4Moby(params->bottom);

    switch (substate) {
    case 0: {
        VEC3 goal;
        VEC2 start;

        start.x = moby->pos.x;
        start.y = moby->pos.z;
        SubtractXZ(&goal, &start, &alert->point);
        SetLengthXZ(&goal, 1.0f);
        AddXZ(&goal, &alert->point);
        Navigate_SetTargetPos__FP8NavigatePC4VEC3b(params, &goal, 1);
        break;
    }
    case 1:
        params->field_1C = 0.0f;
        params->field_24 = 0.0f;
        params->field_20 = 0.0f;
        params->field_08 = 0;
        params->field_0C = 0;
        params->bottom->mode = 2;
        break;
    }
    data->substate = substate;
}
