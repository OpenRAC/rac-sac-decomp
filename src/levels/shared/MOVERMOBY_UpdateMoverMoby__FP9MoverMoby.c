/* MOVERMOBY_UpdateMoverMoby__FP9MoverMoby -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Carries an object along with the moby it rides on. Looks for a new mover when
 * there is none, and can destroy the object together with its mover.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC4 row[4]; } MATRIX4;
typedef struct { VEC3 row[4]; } MATRIX43;

struct Moby;

typedef struct MobyClass {
    char pad_00[0x28];
    void (*onMoved)(struct Moby *moby);     /* 0x28 */
} MobyClass;

typedef struct MobyType {
    char pad_00[0x10];
    MobyClass *info;                        /* 0x10 */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    MobyType *type;                         /* 0x40 */
    char pad_44[0x20];
    unsigned int flags;                     /* 0x64 */
} Moby;

typedef struct MoverConfig {
    float range;                            /* 0x00 */
    unsigned int interval;                  /* 0x04 */
    unsigned int mask;                      /* 0x08 */
    unsigned int value;                     /* 0x0C */
    unsigned char destroyWithMover;         /* 0x10 */
    unsigned char rigidOnly;                /* 0x11 */
    unsigned char search;                   /* 0x12 */
} MoverConfig;

typedef struct MoverMoby {
    Moby *mover;                            /* 0x00 */
    MATRIX43 moverMatrix;                   /* 0x04 */
    MATRIX43 localMatrix;                   /* 0x34 */
    unsigned int searchFrame;               /* 0x64 */
    Moby *moby;                             /* 0x68 */
    const MoverConfig *config;              /* 0x6C */
} MoverMoby;

extern unsigned int g_frameCount;
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void MOVERMOBY_FindMoverMoby__FP9MoverMoby(MoverMoby *self);
extern void MatrixMul__FP7MATRIX4PC8MATRIX43PC7MATRIX4(MATRIX4 *out, const MATRIX43 *a, const MATRIX4 *b);
extern void VEC_CopyMat__FP8MATRIX43PC7MATRIX4(MATRIX43 *out, const MATRIX4 *in);

void MOVERMOBY_UpdateMoverMoby__FP9MoverMoby(MoverMoby *self)
{
    if (self->mover != 0 && (self->mover->flags & 0xF) != 1) {
        if (self->config->destroyWithMover) {
            MOBY_DestroyMoby__FP4MobybN21(self->moby, 1, 1, 1);
            return;
        }
        self->mover = 0;
    }
    if (self->mover == 0 && self->config->search && g_frameCount - self->searchFrame >= self->config->interval) {
        MOVERMOBY_FindMoverMoby__FP9MoverMoby(self);
    }
    if (self->mover != 0) {
        MatrixMul__FP7MATRIX4PC8MATRIX43PC7MATRIX4(&self->moby->matrix, &self->localMatrix, &self->mover->matrix);
        VEC_CopyMat__FP8MATRIX43PC7MATRIX4(&self->moverMatrix, &self->mover->matrix);
        if (self->moby->type->info->onMoved != 0) {
            self->moby->type->info->onMoved(self->moby);
        }
    }
}
