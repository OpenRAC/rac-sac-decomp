/* func_00102AE0 -- 176 bytes.
 *
 * A function of the boot executable at 0x00102AE0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Builds a 4x4 matrix that maps to a rectangle of the screen:
 * the scale is half the width and half the height of the rectangle, with the
 * vertical axis turned over, the translation is the screen center plus the
 * given offset, and the depth is a sixteenth of the far depth value.
 */

typedef struct Vector
{
    float x;
    float y;
    float z;
    float w;
} Vector;

typedef struct Matrix
{
    Vector row[4];
} Matrix;

static __inline__ void SetVector(Vector *v, float x, float y, float z, float w)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

typedef struct Screen
{
    char pad_000[0x250];
    float near_depth;           /* 0x250 */
    float far_depth;            /* 0x254 */
    int unk_258;
    int unk_25C;
    float center_x;             /* 0x260 */
    float center_y;             /* 0x264 */
} Screen;

typedef struct Rect
{
    unsigned short x;           /* 0x00 */
    unsigned short y;           /* 0x02 */
    unsigned short width;       /* 0x04 */
    unsigned short height;      /* 0x06 */
} Rect;

void func_00102AE0(Screen *self, Matrix *matrix, Rect *rect,
                   float x, float y)
{
    float depth = self->far_depth * 0.0625f;
    float left = self->center_x + x;
    float top = self->center_y + y;

    SetVector(&matrix->row[0], rect->width * 0.5f, 0.0f, 0.0f, 0.0f);
    SetVector(&matrix->row[1], 0.0f, -(float)rect->height * 0.5f, 0.0f, 0.0f);
    SetVector(&matrix->row[2], 0.0f, 0.0f, -depth, 0.0f);
    SetVector(&matrix->row[3], left, top, depth, 1.0f);
}
