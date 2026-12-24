/* RenderSprite__13AglLoadScreenPQ213AglLoadScreen6Sprite -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws one load-screen sprite as a rectangle: the sprite's position and
 * size, with a frame offset derived from its cell size, using the sprite's
 * texture.
 */

typedef struct AVec4 {
    float x;
    float y;
    float z;
    float w;
} AVec4;

struct AglLoadScreen;

struct AglLoadScreenSprite {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float w;                    /* 0x08 */
    float h;                    /* 0x0C */
    float cell;                 /* 0x10 */
    float frame;               /* 0x14 */
    char *tex;                  /* 0x18: texture object, its AgxTexture at +0x38 */
};

extern float floorf(float x);
extern void RenderRect__13AglLoadScreenRC5AVec4T1R10AgxTextureb(struct AglLoadScreen *self,
        const AVec4 *a, const AVec4 *b, void *texture, int flag);

static __inline__ void SetVec4(AVec4 *v, float x, float y, float z, float w)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

void RenderSprite__13AglLoadScreenPQ213AglLoadScreen6Sprite(struct AglLoadScreen *self,
        struct AglLoadScreenSprite *s)
{
    AVec4 a;
    AVec4 b;
    float inv;
    float q;

    inv = 1.0f / s->cell;
    q = inv * floorf(s->frame);
    SetVec4(&a, s->x, s->y, q, 0.0f);
    SetVec4(&b, s->x + s->w, s->y + s->h, q + inv, 1.0f);
    RenderRect__13AglLoadScreenRC5AVec4T1R10AgxTextureb(self, &a, &b, s->tex + 0x38, 0);
}
