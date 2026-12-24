/* Lvl10Door_SetDoorRotation__FP4Mobyf -- 824 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the door to an angle and pushes the living gadgebots out of its leaf
 * and out of the arc it sweeps.
 */

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct MATRIX3 {
    VEC4 row[3];                    /* 0x00 */
} MATRIX3;

typedef struct MobyType {
    char pad_00[0xC];
    struct Moby *mobys;             /* 0x0C */
    char pad_10[0x2C];
    int numMobys;                   /* 0x3C */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x24];
    unsigned char flags;            /* 0x64 */
    char pad_65[0x1B];
} Moby;

extern float sqrtf(float x);
extern MATRIX4 *LEVEL_GetBackupMobyMatrix__FPC4Moby(const Moby *moby);
extern void VEC_ConstructRotYMat3__FP7MATRIX3f(MATRIX3 *matrix, float angle);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(MATRIX4 *output, const MATRIX4 *input, const MATRIX3 *rotation);
extern void Lvl10Door_Moved__FP4Moby(Moby *self);
extern MobyType *GadgetBot_GetType__Fv(void);
extern int GadgetBot_IsDead__FP4Moby(Moby *bot);
extern int GU_IsPointToLeft__H2Z4VEC4Z4VEC2_PCX01PCX11_b(const VEC4 *direction, const VEC2 *point);
extern void MOBY_Moved__FP4Moby(Moby *moby);

static __inline__ float Dot(const VEC4 *a, const VEC4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void SubtractXZ(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
    out->y = 0.0f;
}

static __inline__ void AddXZ(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x + b->x;
    out->z = a->z + b->z;
}

static __inline__ void AddScaledXZ(VEC4 *out, const VEC4 *from, const VEC2 *dir, float distance)
{
    out->x = from->x + dir->x * distance;
    out->z = from->z + dir->y * distance;
}

/* Projects a vector on an axis of any length. */
static __inline__ void Project(VEC4 *out, const VEC4 *v, const VEC4 *axis)
{
    float t = Dot(axis, v) / Dot(axis, axis);

    out->x = t * axis->x;
    out->y = t * axis->y;
    out->z = t * axis->z;
}

void Lvl10Door_SetDoorRotation__FP4Mobyf(Moby *self, float angle)
{
    MATRIX3 rotation;
    MATRIX4 *closed = LEVEL_GetBackupMobyMatrix__FPC4Moby(self);
    unsigned int i;

    VEC_ConstructRotYMat3__FP7MATRIX3f(&rotation, angle);
    VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(&self->matrix, closed, &rotation);
    Lvl10Door_Moved__FP4Moby(self);

    for (i = 0; i < GadgetBot_GetType__Fv()->numMobys; i++) {
        Moby *bot = &GadgetBot_GetType__Fv()->mobys[i];
        VEC4 *botPos;
        VEC4 delta;
        float distanceSq;

        if (!(bot->flags & 1) || GadgetBot_IsDead__FP4Moby(bot))
            continue;

        SubtractXZ(&delta, &bot->matrix.pos, &self->matrix.pos);
        botPos = &bot->matrix.pos;
        distanceSq = delta.x * delta.x + delta.z * delta.z;

        if (distanceSq <= 1.0f) {
            {
                VEC4 axis;
                VEC4 along;
                VEC2 away;
                VEC4 nearest;
                float awaySq;

                axis.x = self->matrix.right.x;
                axis.y = self->matrix.right.y;
                axis.z = self->matrix.right.z;
                Project(&along, &delta, &axis);
                away.x = delta.x - along.x;
                away.y = delta.z - along.z;
                awaySq = away.x * away.x + away.y * away.y;
                if (awaySq <= 0.25f) {
                    float scale;

                    AddXZ(&nearest, &self->matrix.pos, &along);
                    scale = 0.5f / sqrtf(awaySq);
                    botPos->x = nearest.x + away.x * scale;
                    botPos->z = nearest.z + away.y * scale;
                }
            }
        }

        if (distanceSq <= 1.71609986f) {
            VEC2 dir;
            float distance = sqrtf(distanceSq);
            float scale = 1.0f / distance;

            dir.x = scale * delta.x;
            dir.y = scale * delta.z;
            if (!GU_IsPointToLeft__H2Z4VEC4Z4VEC2_PCX01PCX11_b(&closed->right, &dir)) {
                float reach = ((dir.x * closed->right.x + dir.y * closed->right.z) * 0.5f + 0.5f) * 1.31f;

                if (distance < reach) {
                    AddScaledXZ(botPos, &self->matrix.pos, &dir, reach);
                }
            }
        }
        MOBY_Moved__FP4Moby(bot);
    }
}
