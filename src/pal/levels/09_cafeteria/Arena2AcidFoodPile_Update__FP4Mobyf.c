/* Arena2AcidFoodPile_Update__FP4Mobyf -- 976 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Spins a food pile and grows or shrinks it, fading it out before it is destroyed.
 */

typedef struct {
    float m[4][4];
} MATRIX4;

typedef struct {
    float re;          /* 0x00 */
    float im;          /* 0x04 */
    float rot_re;      /* 0x08 */
    float rot_im;      /* 0x0C */
    float scale;       /* 0x10 */
    MATRIX4 saved;     /* 0x14 */
} AcidFoodPileData;

typedef struct Moby {
    MATRIX4 mat;       /* 0x00 */
    char pad_40[0x18];
    AcidFoodPileData *data; /* 0x58 */
    char pad_5C[8];
    unsigned int flags;     /* 0x64 */
    unsigned int color;     /* 0x68 */
    char pad_6C[4];
    float timer;            /* 0x70 */
} Moby;

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);

/* Scales the first three components of a row. */
static inline void scale_row(float *row, float s)
{
    row[0] *= s;
    row[1] *= s;
    row[2] *= s;
}

static inline void scale3(MATRIX4 *m, float s)
{
    scale_row(m->m[0], s);
    scale_row(m->m[1], s);
    scale_row(m->m[2], s);
}

static inline void copy_mat(MATRIX4 *dst, const MATRIX4 *src)
{
    dst->m[2][0] = src->m[2][0];
    dst->m[2][1] = src->m[2][1];
    dst->m[2][2] = src->m[2][2];
    dst->m[2][3] = src->m[2][3];
    dst->m[0][0] = src->m[0][0];
    dst->m[0][1] = src->m[0][1];
    dst->m[0][2] = src->m[0][2];
    dst->m[0][3] = src->m[0][3];
    dst->m[1][0] = src->m[1][0];
    dst->m[1][1] = src->m[1][1];
    dst->m[1][2] = src->m[1][2];
    dst->m[1][3] = src->m[1][3];
    dst->m[3][0] = src->m[3][0];
    dst->m[3][1] = src->m[3][1];
    dst->m[3][2] = src->m[3][2];
    dst->m[3][3] = src->m[3][3];
}

void Arena2AcidFoodPile_Update__FP4Mobyf(Moby *self)
{
    AcidFoodPileData *d = self->data;
    float s;
    float a;
    float b;

    s = 1.0f / (d->re + 1.0f);
    scale3(&self->mat, s);
    a = d->re;
    b = d->im;
    d->re = d->rot_re * a - d->rot_im * b;
    d->im = d->rot_re * b + d->rot_im * a;
    scale3(&self->mat, d->re + 1.0f);

    self->timer -= 1.0f;
    if (self->timer < 50.0f) {
        self->flags |= 0x40;
        self->color = ((int)(self->timer / 50.0f * 255.0f) << 24) | 0xFFFFFF;
        if (d->scale > 0.0f) {
            d->scale -= 1.0f / 25.0f;
            if (d->scale <= 0.0f) {
                d->scale = 0.0f;
            }
            copy_mat(&self->mat, &d->saved);
            scale3(&self->mat, d->scale);
        }
    } else if (d->scale < 1.0f) {
        if (d->scale == 0.0f) {
            copy_mat(&d->saved, &self->mat);
        }
        d->scale += 1.0f / 25.0f;
        if (d->scale >= 1.0f) {
            d->scale = 1.0f;
        }
        copy_mat(&self->mat, &d->saved);
        scale3(&self->mat, d->scale);
    }
    if (self->timer < 0.0f) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    }
}
