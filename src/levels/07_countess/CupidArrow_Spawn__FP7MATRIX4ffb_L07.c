/* CupidArrow_Spawn__FP7MATRIX4ffb -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a cupid arrow at the given matrix and records its launch values and
 * origin; a fired arrow plays its launch sound, any other one is flagged.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;
    VEC4 up;                    /* +0x10 */
    VEC4 fwd;                   /* +0x20 */
    VEC3 pos;                   /* +0x30 */
    float unk_3C;
} MATRIX4;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* +0x45 */
    char pad_46[0x12];
    void *state;                /* +0x58 */
    char pad_5C[8];
    unsigned int flags;         /* +0x64 */
    char pad_68[8];
    int target;                 /* +0x70 */
} Moby;

typedef struct CupidArrowState {
    float speed;                /* +0x00 */
    float range;                /* +0x04 */
    VEC3 origin;                /* +0x08 */
} CupidArrowState;

struct MobyType;

extern struct MobyType *D_L07_0025B0B4;
extern Moby *MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(const struct MobyType *type, unsigned int uid, const MATRIX4 *mtx, unsigned int flags, void *data);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const void *pos, float f0, float f1, int flag, float f2, float f3, float f4);

static __inline__ void Vec3_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void CupidArrow_Spawn__FP7MATRIX4ffb(MATRIX4 *matrix, float speed, float range, int fired)
{
    Moby *moby = MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(D_L07_0025B0B4, 0x57FF8069, matrix, 0xFF, 0);

    if (moby != 0) {
        CupidArrowState *state = moby->state;

        state->speed = speed;
        state->range = range;
        Vec3_Copy(&state->origin, &matrix->pos);
        moby->target = 0;
        if (fired) {
            SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0xC1022FEE, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            moby->mode = 2;
        } else {
            moby->flags |= 0x20;
        }
    }
}
