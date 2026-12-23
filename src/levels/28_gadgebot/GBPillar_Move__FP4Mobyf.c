/* GBPillar_Move__FP4Mobyf -- 380 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the pillar up or down within its limits, together with the object
 * attached to it and the gadget bots that stand on it.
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
    unsigned char flags;                    /* 0x64 */
    char pad_65[0x1B];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                            /* 0x0C */
    char pad_10[0x2C];
    unsigned int numMobys;                  /* 0x3C */
} MobyType;

extern MATRIX4 *LEVEL_GetBackupMobyMatrix__FPC4Moby(const Moby *moby);
extern MobyType *GadgetBot_GetType__Fv(void);
extern Moby *MOBYCOLL_FindMobyWithDownRay__FPC4VEC3fiii25MobyFormCollisionCategory(const VEC3 *pos, float length, int a, int b, int c, int category);
extern void MOBY_Moved__FP4Moby(Moby *moby);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void GBPillar_Move__FP4Mobyf(Moby *self, float distance)
{
    PillarParams *params = self->params;
    PillarState *state = self->state;
    Moby *attached;
    float bottom;
    float top;
    unsigned int i;

    state->atTop = 0;
    self->matrix.pos.y += distance;
    bottom = LEVEL_GetBackupMobyMatrix__FPC4Moby(self)->pos.y;
    top = bottom + params->height;
    if (self->matrix.pos.y < bottom) {
        distance += bottom - self->matrix.pos.y;
        self->matrix.pos.y = bottom;
    } else if (self->matrix.pos.y > top) {
        state->atTop = 1;
        distance -= self->matrix.pos.y - top;
        self->matrix.pos.y = top;
    }
    MOBY_Moved__FP4Moby(self);
    attached = params->attached;
    if (attached != 0) {
        attached->matrix.pos.y += distance;
        MOBY_Moved__FP4Moby(attached);
    }
    for (i = 0; i < GadgetBot_GetType__Fv()->numMobys; i++) {
        Moby *bot = &GadgetBot_GetType__Fv()->mobys[i];

        if (bot->flags & 1) {
            VEC3 pos;

            CopyVec3(&pos, &bot->matrix.pos);
            pos.y += 0.25f;
            if (MOBYCOLL_FindMobyWithDownRay__FPC4VEC3fiii25MobyFormCollisionCategory(&pos, 0.5f, 0x29, 1, 0x10, 0) == self) {
                bot->matrix.pos.y += distance;
                MOBY_Moved__FP4Moby(bot);
            }
        }
    }
}
