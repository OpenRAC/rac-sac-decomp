/* RonnCam_Init__FP4Moby -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initialises the camera record hanging off the object: stores the object
 * link, clears a word, copies the object's 4x4 matrix into the record (rows
 * 2 first, then 0, 1 and 3), and stores the reciprocal of a scale value.
 * Returns 1.
 *
 * Adapted from rac5-sm-decomp src/levels/08_dayni_moon/LEVEL_08_1CA418.c.
 */

struct RonnCamY {
    char pad_00[8];
    float *z;                   /* 0x08 */
};

struct RonnCamX {
    char pad_00[4];
    struct RonnCamY *y;         /* 0x04 */
    char pad_08[4];
    float f0C;                  /* 0x0C */
};

struct RonnCamRec {
    void *link;                 /* 0x00 */
    int w4;                     /* 0x04 */
    float f08;                  /* 0x08 */
    float m[16];                /* 0x0C */
    char pad_4C[0x64 - 0x4C];
    float inv64;                /* 0x64 */
};

struct RonnCamMoby {
    float m[16];                /* 0x00 */
    char pad_40[0x54 - 0x40];
    struct RonnCamX *x;         /* 0x54 */
    struct RonnCamRec *rec;     /* 0x58 */
};

int RonnCam_Init__FP4Moby(struct RonnCamMoby *self)
{
    struct RonnCamRec *rec;
    struct RonnCamX *x;
    float *dst;

    rec = self->rec;
    x = self->x;
    dst = rec->m;
    dst[8] = self->m[8];
    dst[9] = self->m[9];
    dst[10] = self->m[10];
    dst[11] = self->m[11];
    dst[0] = self->m[0];
    dst[1] = self->m[1];
    dst[2] = self->m[2];
    dst[3] = self->m[3];
    dst[4] = self->m[4];
    dst[5] = self->m[5];
    dst[6] = self->m[6];
    dst[7] = self->m[7];
    dst[12] = self->m[12];
    dst[13] = self->m[13];
    dst[14] = self->m[14];
    dst[15] = self->m[15];
    rec->link = self;
    rec->w4 = 0;
    rec->f08 = x->f0C;
    rec->inv64 = 1.0f / *x->y->z;
    return 1;
}
