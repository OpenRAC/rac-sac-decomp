/* HenchbotHighStakes_Update__FP4Mobyf -- 432 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates a high stakes henchbot: removes it once it has fallen too low, holds
 * its card in front of it and runs its state machine.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                        /* 0x00 */
} MATRIX4;

typedef struct StateMachine {
    void *first;
    void *current;
} StateMachine;

typedef struct Moby {
    MATRIX4 matrix;                     /* 0x00 */
    char pad_40[5];
    unsigned char mode;                 /* 0x45 */
    char pad_46[0x12];
    void *content;                      /* 0x58 */
} Moby;

typedef struct HenchbotHighStakesContent {
    char pad_00[0x58];
    Moby *card;                         /* 0x58 */
    char pad_5C[4];
    float lowestHeight;                 /* 0x60 */
    char pad_64[4];
    StateMachine machine;               /* 0x68 */
} HenchbotHighStakesContent;

extern const VEC3 G_UpVector;

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void HighStakesCard_Move__FP4MobyP7MATRIX4P4VEC3(Moby *moby, MATRIX4 *matrix, VEC3 *position);
extern void HighStakesCard_FlipCard__FP4Moby(Moby *moby);
extern void Update__12StateMachinef(StateMachine *self, float dt);

static __inline__ void SetMatrix(MATRIX4 *m, float m20, float m21, float m22, float m23,
                                 float m00, float m01, float m02, float m03,
                                 float m10, float m11, float m12, float m13,
                                 float m30, float m31, float m32, float m33)
{
    m->row[2].x = m20;
    m->row[2].y = m21;
    m->row[2].z = m22;
    m->row[2].w = m23;
    m->row[0].x = m00;
    m->row[0].y = m01;
    m->row[0].z = m02;
    m->row[0].w = m03;
    m->row[1].x = m10;
    m->row[1].y = m11;
    m->row[1].z = m12;
    m->row[1].w = m13;
    m->row[3].x = m30;
    m->row[3].y = m31;
    m->row[3].z = m32;
    m->row[3].w = m33;
}

static __inline__ void Translate(MATRIX4 *m, const VEC3 *offset)
{
    m->row[3].x += offset->x;
    m->row[3].y += offset->y;
    m->row[3].z += offset->z;
}

/* out = a + b * scale */
static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

/* out = a - b * scale */
static __inline__ void SubtractScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x - b->x * scale;
    out->y = a->y - b->y * scale;
    out->z = a->z - b->z * scale;
}

void HenchbotHighStakes_Update__FP4Mobyf(Moby *self, float dt)
{
    HenchbotHighStakesContent *content = self->content;

    if (self->matrix.row[3].y < content->lowestHeight) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }
    if (content->card != 0) {
        MATRIX4 matrix;
        VEC3 position;

        SetMatrix(&matrix,
                  self->matrix.row[2].x, self->matrix.row[2].y,
                  self->matrix.row[2].z, self->matrix.row[2].w,
                  self->matrix.row[0].x, self->matrix.row[0].y,
                  self->matrix.row[0].z, self->matrix.row[0].w,
                  self->matrix.row[1].x, self->matrix.row[1].y,
                  self->matrix.row[1].z, self->matrix.row[1].w,
                  self->matrix.row[3].x, self->matrix.row[3].y,
                  self->matrix.row[3].z, self->matrix.row[3].w);
        Translate(&matrix, &G_UpVector);
        AddScaled(&position, (VEC3 *)&self->matrix.row[3], (VEC3 *)&self->matrix.row[2], 0.35f);
        SubtractScaled(&position, &position, &G_UpVector, -0.5f);
        HighStakesCard_Move__FP4MobyP7MATRIX4P4VEC3(content->card, &matrix, &position);
        if (content->card->mode == 5)
            HighStakesCard_FlipCard__FP4Moby(content->card);
    }
    Update__12StateMachinef(&content->machine, dt);
}
