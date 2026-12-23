/* GBPillar_FallIfNecessary__FP4Moby -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets a pillar that nobody drives sink slowly, unless it has reached the top.
 * Returns whether it moved.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

struct Moby;

typedef struct PillarParams {
    struct Moby *widget;                    /* 0x00 */
    struct Moby *wheel;                     /* 0x04 */
    struct Moby *attached;                  /* 0x08 */
    float height;                           /* 0x0C */
    char pad_10[4];
    unsigned char falls;                    /* 0x14 */
    unsigned char locksAtTop;               /* 0x15 */
    unsigned char staysActive;              /* 0x16 */
} PillarParams;

typedef struct GridEntry {
    unsigned short index;                   /* 0x00, 0xFFFF when it is in no grid */
    unsigned char unk_02;
    unsigned char grid;                     /* 0x03 */
    const struct Moby *moby;                /* 0x04 */
} GridEntry;

typedef struct PillarState {
    int atTop;                              /* 0x00 */
    GridEntry entry;                        /* 0x04 */
    float speed;                            /* 0x0C */
    unsigned int sound;                     /* 0x10 */
    unsigned char activated;                /* 0x14 */
} PillarState;

typedef struct MATRIX4 {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    float pad_3C;
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[0x14];
    PillarParams *params;                   /* 0x54 */
    PillarState *state;                     /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
    char pad_68[0x18];
} Moby;

extern MATRIX4 *LEVEL_GetBackupMobyMatrix__FPC4Moby(const Moby *moby);
extern int GBPillar_CanMove__FP4Mobyb(Moby *self, int up);
extern void GBPillar_Move__FP4Mobyf(Moby *self, float distance);

typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool IsZero(float a)
{
    Bool result;

    result.value = __builtin_fabsf(a) <= 0.00001f;
    return result;
}

static __inline__ Bool IsNear(float a, float b)
{
    return IsZero(a - b);
}

int GBPillar_FallIfNecessary__FP4Moby(Moby *self)
{
    PillarParams *params = self->params;
    PillarState *state = self->state;

    if (params->falls) {
        if (IsNear(self->matrix.pos.y, LEVEL_GetBackupMobyMatrix__FPC4Moby(self)->pos.y + params->height).value) {
            return 0;
        }
        if (GBPillar_CanMove__FP4Mobyb(self, 0)) {
            GBPillar_Move__FP4Mobyf(self, -state->speed * 0.3f);
            return 1;
        }
    }
    return 0;
}
