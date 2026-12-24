/* OmniKeyController_UpdateParticles__Fb -- 572 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shrinks and moves the minigame's particles unless it is paused, removes the ones
 * that have vanished, and draws the rest as sprites in one mesh.
 */

typedef struct {
    float x, y;                     /* 0x00 */
    float dx, dy;                   /* 0x08 */
    float size;                     /* 0x10 */
    float shrink;                   /* 0x14 */
    unsigned int color;             /* 0x18 */
} Particle;

typedef struct {
    int uv;                         /* 0x00 */
    unsigned int color;             /* 0x04 */
    short x, y, z;                  /* 0x08 */
    short pad_0E;
} SpriteVert;

extern int D_L04_0028AAC0;                  /* number of live particles */
extern Particle D_L04_003D3390[];           /* the particles */
extern unsigned int D_L04_003D4190;         /* their texture */
extern SpriteVert *DRAW_GetVertexBuffer__Fv(void);
extern unsigned int DRAW_GetVertexBufferSpace__Fv(void);
extern int TEXMGR_GetWidth__FUi(unsigned int tex);
extern int TEXMGR_GetHeight__FUi(unsigned int tex);
extern void DRAW_PushMesh__FiUii(int numVerts, unsigned int texture, int flags);

/* Writes the first corner of a particle's sprite, r before its centre. */
#define PUT_FIRST_CORNER(v, p, r) \
    do { \
        (v)->uv = 0; \
        (v)->x = (p)->x - (r); \
        (v)->y = (p)->y - (r); \
        (v)->z = -1; \
        (v)->color = (p)->color; \
    } while (0)

/* Writes the opposite corner, r after the centre, with the texture's far coordinates. */
#define PUT_LAST_CORNER(v, p, r, uvEnd) \
    do { \
        (v)->uv = (uvEnd); \
        (v)->color = (p)->color; \
        (v)->x = (p)->x + (r); \
        (v)->y = (p)->y + (r); \
        (v)->z = -1; \
    } while (0)

void OmniKeyController_UpdateParticles__Fb(int paused)
{
    SpriteVert *vert;
    SpriteVert *end;
    unsigned int texture;
    int size;
    int i;

    if (D_L04_0028AAC0 == 0) {
        return;
    }
    vert = DRAW_GetVertexBuffer__Fv();
    end = vert + (DRAW_GetVertexBufferSpace__Fv() / 32) * 2;
    texture = D_L04_003D4190 >> 20;
    size = TEXMGR_GetWidth__FUi(texture) | TEXMGR_GetHeight__FUi(texture) << 16;
    for (i = 0; i < D_L04_0028AAC0; i++) {
        Particle *p = &D_L04_003D3390[i];
        SpriteVert *corner;
        float radius;

        if (!paused) {
            p->size -= p->shrink;
            if (p->size <= 0.0f) {
                D_L04_0028AAC0--;
                *p = D_L04_003D3390[D_L04_0028AAC0];
                i--;
                continue;
            }
            p->x += p->dx;
            p->y += p->dy;
        }
        if (end - vert < 2) {
            D_L04_0028AAC0 = i;
            break;
        }
        radius = p->size * 10.0f;
        corner = vert + 1;
        PUT_FIRST_CORNER(vert, p, radius);
        PUT_LAST_CORNER(corner, p, radius, size);
        vert += 2;
    }
    if (D_L04_0028AAC0 != 0) {
        DRAW_PushMesh__FiUii(D_L04_0028AAC0 * 2, D_L04_003D4190, 0);
    }
}
