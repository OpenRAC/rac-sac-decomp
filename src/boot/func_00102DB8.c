/* func_00102DB8 -- 420 bytes.
 *
 * Prepares the matrices of the loading screen: the view from the origin along
 * the third axis, its inverse, the projection of the camera with its product
 * with the view, the one of the flat pictures, and the clipping matrix, whose
 * scale follows the width of the screen and the tangent of half the field of
 * view.
 */

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) VEC4;
typedef struct {
    float m[4][4];
} __attribute__((aligned(16))) MATRIX4;

typedef struct {
    char pad_000[0xC];
    unsigned int width;             /* 0x00C */
    unsigned int height;            /* 0x010 */
    char pad_014[0x26C];
    float fov;                      /* 0x280 */
    float aspect;                   /* 0x284 */
    float near_z;                   /* 0x288 */
    float far_z;                    /* 0x28C */
    char pad_290[0x10];
    MATRIX4 projection;             /* 0x2A0 */
    MATRIX4 flat;                   /* 0x2E0 */
    MATRIX4 view;                   /* 0x320 */
    MATRIX4 inverse_view;           /* 0x360 */
    MATRIX4 view_projection;        /* 0x3A0 */
    MATRIX4 view_flat;              /* 0x3E0 */
    MATRIX4 clip;                   /* 0x420 */
    MATRIX4 view_clip;              /* 0x460 */
} Screen;

typedef struct {
    short x, y, w, h;
} Rect;

extern void func_00179E20(MATRIX4 *out, VEC4 *position, VEC4 *forward, VEC4 *up);
extern void func_00179368(MATRIX4 *out, MATRIX4 *in);
extern void func_00179998(MATRIX4 *out);
extern void func_001790F0(MATRIX4 *out, MATRIX4 *a, MATRIX4 *b);
extern void func_00102C90(Screen *self, MATRIX4 *out, float fov, float aspect, float near_z, float far_z);
extern void func_00102AE0(Screen *self, MATRIX4 *out, Rect *rect, float near_z, float far_z);
extern void func_00102B90(Screen *self, MATRIX4 *out, int unused, float near_z, float far_z, float scale);
extern float func_0017AB90(float x);

/* The scale of the clipping matrix. */
static __inline__ float Scale(const Screen *self)
{
    return (float)self->width * 0.5f / func_0017AB90(self->fov * 0.5f);
}

void func_00102DB8(Screen *self)
{
    VEC4 position = { 0.0f, 0.0f, 0.0f, 0.0f };
    VEC4 forward = { 0.0f, 0.0f, -1.0f, 0.0f };
    VEC4 up = { 0.0f, -1.0f, 0.0f, 0.0f };
    Rect rect;

    func_00179E20(&self->view, &position, &forward, &up);
    func_00179368(&self->inverse_view, &self->view);
    func_00179998(&self->inverse_view);
    func_00102C90(self, &self->projection, self->fov, self->aspect, self->near_z, self->far_z);
    func_001790F0(&self->view_projection, &self->projection, &self->view);
    rect.x = 0;
    rect.y = 0;
    rect.w = self->width;
    rect.h = self->height;
    func_00102AE0(self, &self->flat, &rect, 0.0f, 0.0f);
    func_001790F0(&self->view_flat, &self->flat, &self->view_projection);
    func_00102B90(self, &self->clip, 0, self->near_z, self->far_z,
                  Scale(self));
    func_001790F0(&self->view_clip, &self->clip, &self->view);
}
