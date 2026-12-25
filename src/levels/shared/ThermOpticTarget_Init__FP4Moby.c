/* ThermOpticTarget_Init__FP4Moby -- 528 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the material of the alien code, takes the size of the target from the
 * scale of its matrix, normalizes the two axes and lifts the target a little
 * along the second one.
 */

typedef struct TargetProps {
    unsigned char codeIndex;                /* 0x00 */
    int levelId;                            /* 0x04 */
} TargetProps;

typedef struct TargetState {
    int levelId;                            /* 0x00 */
    float halfWidth;                        /* 0x04 */
    float halfHeight;                       /* 0x08 */
    unsigned char captured;                 /* 0x0C */
    unsigned int material;                  /* 0x10 */
} TargetState;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 forward;                           /* 0x10 */
    VEC4 up;                                /* 0x20 */
    VEC4 pos;                               /* 0x30 */
    char pad_40[0x14];
    TargetProps *props;                     /* 0x54 */
    TargetState *state;                     /* 0x58 */
} Moby;

extern int G_levelId;
extern int GLOBALVARS_HasAlienCodeBeenFound__FUiUi(unsigned int level, unsigned int code);
extern float sqrtf(float x);

static __inline__ float Length(const VEC4 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Scale(VEC4 *v, float scale)
{
    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
}

static __inline__ void AddScaled(VEC4 *out, const VEC4 *dir, float scale)
{
    out->x += dir->x * scale;
    out->y += dir->y * scale;
    out->z += dir->z * scale;
}

int ThermOpticTarget_Init__FP4Moby(Moby *self)
{
    TargetProps *props = self->props;
    TargetState *state = self->state;
    float width;
    float height;

    state->levelId = props->levelId ? props->levelId : G_levelId;
    if (GLOBALVARS_HasAlienCodeBeenFound__FUiUi(state->levelId, props->codeIndex))
        state->captured = 1;
    else
        state->captured = 0;
    state->material = (state->levelId + props->codeIndex + G_levelId) % 6u;
    width = Length(&self->right);
    Scale(&self->right, 1.0f / width);
    state->halfWidth = width * 0.5f;
    height = Length(&self->forward);
    Scale(&self->forward, 1.0f / height);
    state->halfHeight = height * 0.5f;
    AddScaled(&self->pos, &self->forward, 0.05f);
    return 1;
}
