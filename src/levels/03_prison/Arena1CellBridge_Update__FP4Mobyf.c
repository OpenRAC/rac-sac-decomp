/* Arena1CellBridge_Update__FP4Mobyf -- 556 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the cell bridge: it rides at its height above its base, slides forward until it
 * is 9.5 units away from where it started, and slides back the same way.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    VEC3 right;                     /* 0x00 */
    float right_w;                  /* 0x0C */
    VEC3 up;                        /* 0x10 */
    float up_w;                     /* 0x1C */
    VEC3 forward;                   /* 0x20 */
    float forward_w;                /* 0x2C */
    VEC3 pos;                       /* 0x30 */
    float pos_w;                    /* 0x3C */
    struct MobyType *type;          /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    int target;                     /* 0x70 */
    char pad_74[0xC];
} Moby;

typedef struct CellBridgeState {
    char pad_00[0x18];
    float height;                   /* 0x18 */
    VEC3 start;                     /* 0x1C */
} CellBridgeState;

typedef struct CellBridgeParams {
    Moby *base;                     /* 0x00 */
} CellBridgeParams;

extern void Arena1CellBridge_Moved__FP4Moby(Moby *self);

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *direction, float scale)
{
    out->x += direction->x * scale;
    out->y += direction->y * scale;
    out->z += direction->z * scale;
}

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

void Arena1CellBridge_Update__FP4Mobyf(Moby *self, float dt)
{
    CellBridgeParams *params = self->params;
    CellBridgeState *state = self->state;

    switch (self->mode) {
    case 0:
        self->pos.y = state->height + params->base->pos.y;
        CopyVector(&state->start, &self->pos);
        break;
    case 1:
        AddScaled(&self->pos, &self->forward, 1.2f);
        Arena1CellBridge_Moved__FP4Moby(self);
        if (DistanceSquared(&self->pos, &state->start) >= 90.25f) {
            CopyVector(&state->start, &self->pos);
            self->mode = 2;
        }
        break;
    case 2:
        break;
    case 3:
        AddScaled(&self->pos, &self->forward, -1.2f);
        Arena1CellBridge_Moved__FP4Moby(self);
        if (DistanceSquared(&self->pos, &state->start) >= 90.25f)
            self->mode = 0;
        break;
    }
}
