/* GadgetBotWheel_SetSupportPos__FP4Moby -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the support of a wheel at the position of the wheel, upright and turned
 * along the same axle.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

struct Moby;

typedef struct WheelState {
    char pad_00[0x10];
    struct Moby *support;           /* 0x10 */
} WheelState;

typedef struct Moby {
    VEC3 right;     float unk_0C;
    VEC3 up;        float unk_1C;   /* 0x10 */
    VEC3 forward;   float unk_2C;   /* 0x20 */
    VEC3 pos;       float unk_3C;   /* 0x30 */
    char pad_40[0x18];
    WheelState *state;                /* 0x58 */
} Moby;

extern const VEC3 G_UpVector;
extern void MOBY_Moved__FP4Moby(Moby *moby);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

void GadgetBotWheel_SetSupportPos__FP4Moby(Moby *moby)
{
    WheelState *state = moby->state;
    Moby *support = state->support;

    if (support) {
        Copy(&support->pos, &moby->pos);
        Copy(&support->right, &moby->right);
        Copy(&support->up, &G_UpVector);
        Cross(&support->forward, &support->right, &support->up);
        MOBY_Moved__FP4Moby(state->support);
    }
}
