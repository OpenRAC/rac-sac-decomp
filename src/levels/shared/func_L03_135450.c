/* func_L03_135450 -- 324 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the path follower: loads its spring parameters, starts the current
 * and target sets from them at rest and places the look-ahead point.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct FollowParams {
    float value[5];
} FollowParams;

typedef struct FollowSpring {
    FollowParams pos;               /* 0x00 */
    FollowParams target;            /* 0x14 */
    FollowParams start;             /* 0x28 */
    FollowParams vel;               /* 0x3C */
} FollowSpring;

typedef struct VecSpring {
    VEC3 pos;                       /* 0x00 */
    float vel[3];                   /* 0x0C */
    VEC3 target;                    /* 0x18 */
} VecSpring;

typedef struct Follower {
    char pad_000[0xD70];
    FollowSpring params;            /* 0xD70 */
    FollowParams current;           /* 0xDC0 */
    VecSpring spring;               /* 0xDD4 */
    unsigned char valid;            /* 0xDF8 */
} Follower;

typedef struct FollowConfig {
    char pad_00[0x10];
    void *curve;                    /* 0x10 */
} FollowConfig;

extern void func_L03_1353A8(FollowParams *params, FollowConfig *config);
extern int func_L03_135270(VEC3 *out, float distance, float offset, int segment, float start, void *curve);

static __inline__ void CopyParams(FollowParams *out, const FollowParams *in)
{
    int i;

    for (i = 0; i < 5; i++)
        out->value[i] = in->value[i];
}

static __inline__ void ClearParams(FollowParams *out)
{
    int i;

    for (i = 0; i < 5; i++)
        out->value[i] = 0.0f;
}

static __inline__ void FollowSpring_Reset(FollowParams *pos, FollowParams *target, FollowParams *start, FollowParams *vel)
{
    CopyParams(start, pos);
    CopyParams(target, pos);
    ClearParams(vel);
}

static __inline__ void VecSpring_Reset(VecSpring *spring)
{
    spring->pos = spring->target;
    spring->vel[0] = spring->vel[1] = spring->vel[2] = 0.0f;
}

void func_L03_135450(Follower *self, FollowConfig *config)
{
    func_L03_1353A8(&self->params.pos, config);
    CopyParams(&self->current, &self->params.pos);
    FollowSpring_Reset(&self->params.pos, &self->params.target, &self->params.start, &self->params.vel);
    if (func_L03_135270(&self->spring.target, self->params.pos.value[0], 0.0f, 0, 0.0f, config->curve)) {
        VecSpring_Reset(&self->spring);
        self->valid = 1;
    } else {
        self->valid = 0;
    }
}
