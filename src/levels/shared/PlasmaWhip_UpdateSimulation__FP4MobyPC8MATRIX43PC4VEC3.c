/* PlasmaWhip_UpdateSimulation__FP4MobyPC8MATRIX43PC4VEC3 -- 848 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the nodes of the plasma whip one frame: each node is pulled to its
 * place behind the previous one, follows the swing animation or its own
 * oscillator, and is kept above the ground.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct PLAYER {
    char pad_000[0x1D8];
    float groundHeight;             /* 0x1D8 */
} PLAYER;

typedef struct GadgetData {
    char pad_00[0x5C];
    int level;                      /* 0x5C */
} GadgetData;

typedef struct WhipNodeData {
    VEC3 pos;                       /* 0x00 */
    VEC3 velocity;                  /* 0x0C */
} WhipNodeData;

typedef struct PlasmaWhipOscillator {
    char pad_00[0x20];
} PlasmaWhipOscillator;

typedef struct MOBY_SkinnedModelTag {
    char pad_00[0x1C];
} MOBY_SkinnedModelTag;

typedef struct WhipState {
    PLAYER *player;                 /* 0x000 */
    unsigned int flag_0 : 3;        /* 0x004 */
    unsigned int swinging : 1;
    unsigned int flag_4 : 28;
    char pad_008[0x60];
    VEC3 tip;                       /* 0x068 */
    WhipNodeData nodes[18];         /* 0x074 */
    char pad_224[0xCC];
    PlasmaWhipOscillator osc[18];   /* 0x2F0 */
} WhipState;

typedef struct Moby {
    char pad_00[0x58];
    WhipState *state;               /* 0x58 */
} Moby;

extern const float D_L03_002D7988[];
extern const MOBY_SkinnedModelTag D_L03_002D79F0[];

extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);
extern void PlasmaWhip_AddForce__FP12WhipNodeDataPC4VEC3f(WhipNodeData *node, const VEC3 *target, float strength);
extern void MOBY_SkinnedModelTagGetWorldPos__FPC4MobyPC20MOBY_SkinnedModelTagP4VEC3(const Moby *moby, const MOBY_SkinnedModelTag *tag, VEC3 *out);
extern void PlasmaWhipOscillator_Update__FP20PlasmaWhipOscillatorP12WhipNodeDataPC4VEC3(PlasmaWhipOscillator *self, WhipNodeData *node, const VEC3 *forward);
extern float sqrtf(float x);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

/* Gives v unit length; returns 0 when it is too short for that. */
static __inline__ unsigned char Normalize(VEC3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (square < 9.5367431640625e-7f)
        return 0;
    scale = 1.0f / sqrtf(square);
    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
    return 1;
}

void PlasmaWhip_UpdateSimulation__FP4MobyPC8MATRIX43PC4VEC3(Moby *self, const MATRIX43 *transform, const VEC3 *forward)
{
    WhipState *state = self->state;
    VEC3 previous;
    VEC3 direction;
    float ground;
    float length;
    int i;

    Copy(&previous, &state->tip);
    Copy(&direction, forward);
    ground = state->player->groundHeight + 0.1f;
    length = D_L03_002D7988[GADGET_GetData__FUi(7)->level] * 0.25f;

    for (i = 0; i < 18; i++) {
        WhipNodeData *node = &state->nodes[i];
        VEC3 target, offset;

        VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&node->pos, transform, &node->pos);
        Scale(&node->velocity, &node->velocity, 0.15f);
        AddScaled(&target, &previous, &direction, length);
        PlasmaWhip_AddForce__FP12WhipNodeDataPC4VEC3f(node, &target, 0.50000006f);
        if (state->swinging) {
            MOBY_SkinnedModelTagGetWorldPos__FPC4MobyPC20MOBY_SkinnedModelTagP4VEC3(self, &D_L03_002D79F0[i], &offset);
            PlasmaWhip_AddForce__FP12WhipNodeDataPC4VEC3f(node, &offset, 0.666666746f);
        } else {
            PlasmaWhipOscillator_Update__FP20PlasmaWhipOscillatorP12WhipNodeDataPC4VEC3(&state->osc[i], node, &direction);
        }
        Add(&node->pos, &node->pos, &node->velocity);
        if (node->pos.y < ground)
            node->pos.y = ground;
        Subtract(&offset, &node->pos, &previous);
        if (Normalize(&offset))
            Copy(&direction, &offset);
        Copy(&previous, &state->nodes[i].pos);
    }
}
