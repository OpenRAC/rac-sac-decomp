/* Update__5Glidef -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves Clank while he glides: applies the analog controls, sets his speed from
 * the stick and lets him sink slowly.
 *
 * The distance moved in the horizontal plane is computed and stored but never read, as in
 * the original code.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC2 {
    float x, z;
} VEC2;

typedef struct CLANK {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x74];
    float fallSpeed;            /* 0xB0 */
    char pad_B4[0x84];
    float moveSpeed;            /* 0x138 */
    char pad_13C[0x28];
    float stick;                /* 0x164 */
    char pad_168[0xFC];
    unsigned int abilities;     /* 0x264 */
} CLANK;

typedef struct StateContext {
    char pad_00[0x10];
    CLANK *clank;               /* 0x10 */
} StateContext;

typedef struct Glide {
    int unk_00;
    StateContext *context;      /* 0x04 */
} Glide;

extern void CLANK_UpdateControlsNormal_Analog__FP5CLANK(CLANK *clank);
extern void PLAYER_UpdateMovement__FP6PLAYER(CLANK *player);

static __inline__ void GetXZ(VEC2 *out, const VEC3 *in)
{
    out->x = in->x;
    out->z = in->z;
}

static __inline__ void SubXZ(VEC2 *out, const VEC3 *a, const VEC2 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

void Update__5Glidef(Glide *self, float dt)
{
    CLANK *clank = self->context->clank;
    VEC2 before;
    VEC2 moved;

    clank->abilities |= 0x20;
    GetXZ(&before, &clank->pos);
    CLANK_UpdateControlsNormal_Analog__FP5CLANK(clank);
    PLAYER_UpdateMovement__FP6PLAYER(clank);
    clank->moveSpeed = clank->stick * 0.02f;
    SubXZ(&moved, &clank->pos, &before);
    clank->fallSpeed = 0.0f;
    clank->pos.y -= 0.01f;
}
