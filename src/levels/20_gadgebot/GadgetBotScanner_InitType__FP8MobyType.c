/* GadgetBotScanner_InitType__FP8MobyType -- 844 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the vertices of the scanner's tapered box, in video memory when
 * there is room.
 */

struct MobyType;

/* Textured vertex of the box: packed texture coordinates, then the position. */
typedef struct BoxVert {
    unsigned int uv;            /* 0x00 */
    float x, y, z;              /* 0x04 */
} BoxVert;

#define BOX_VERTS 36
#define NEAR_HALF 0.275f
#define FAR_HALF 0.5f

extern BoxVert *D_L20_00206AEC;

extern void *VRAM_Alloc__FUi(unsigned int size);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);

#define PUT_VERT(vert, tex, px, py, pz) \
    do { \
        BoxVert *p = (vert); \
        p->uv = (tex); \
        p->x = (px); \
        p->y = (py); \
        p->z = (pz); \
    } while (0)

/* One face as a strip of four corners, the first and the last one doubled. */
#define PUT_FACE(v, ax, ay, az, bx, by, bz, cx, cy, cz, dx, dy, dz) \
    do { \
        PUT_VERT(&(v)[0], 0, ax, ay, az); \
        PUT_VERT(&(v)[1], 0, ax, ay, az); \
        PUT_VERT(&(v)[2], uv01, bx, by, bz); \
        PUT_VERT(&(v)[3], uv10, cx, cy, cz); \
        PUT_VERT(&(v)[4], uv11, dx, dy, dz); \
        PUT_VERT(&(v)[5], uv11, dx, dy, dz); \
    } while (0)

void GadgetBotScanner_InitType__FP8MobyType(struct MobyType *type)
{
    BoxVert *v;
    unsigned int uv01, uv10, uv11;

    D_L20_00206AEC = VRAM_Alloc__FUi(BOX_VERTS * sizeof(BoxVert));
    if (D_L20_00206AEC == 0) {
        D_L20_00206AEC = _Alloc__6ApeMemUi10ApeMemPooli(BOX_VERTS * sizeof(BoxVert), 0, 16);
    }
    /* Texture corners: u in the low half, v in the high half. */
    uv01 = 0x80000000;
    uv10 = 0x8000;
    uv11 = 0x80008000;
    v = D_L20_00206AEC;
    PUT_FACE(v,
             NEAR_HALF, -NEAR_HALF, -FAR_HALF,
             NEAR_HALF, NEAR_HALF, -FAR_HALF,
             FAR_HALF, -FAR_HALF, FAR_HALF,
             FAR_HALF, FAR_HALF, FAR_HALF);
    v += 6;
    PUT_FACE(v,
             -NEAR_HALF, -NEAR_HALF, -FAR_HALF,
             -NEAR_HALF, NEAR_HALF, -FAR_HALF,
             -FAR_HALF, -FAR_HALF, FAR_HALF,
             -FAR_HALF, FAR_HALF, FAR_HALF);
    v += 6;
    PUT_FACE(v,
             -FAR_HALF, -FAR_HALF, FAR_HALF,
             -FAR_HALF, FAR_HALF, FAR_HALF,
             FAR_HALF, -FAR_HALF, FAR_HALF,
             FAR_HALF, FAR_HALF, FAR_HALF);
    v += 6;
    PUT_FACE(v,
             -NEAR_HALF, -NEAR_HALF, -FAR_HALF,
             -NEAR_HALF, NEAR_HALF, -FAR_HALF,
             NEAR_HALF, -NEAR_HALF, -FAR_HALF,
             NEAR_HALF, NEAR_HALF, -FAR_HALF);
    v += 6;
    PUT_FACE(v,
             FAR_HALF, FAR_HALF, FAR_HALF,
             NEAR_HALF, NEAR_HALF, -FAR_HALF,
             -FAR_HALF, FAR_HALF, FAR_HALF,
             -NEAR_HALF, NEAR_HALF, -FAR_HALF);
    v += 6;
    PUT_FACE(v,
             FAR_HALF, -FAR_HALF, FAR_HALF,
             NEAR_HALF, -NEAR_HALF, -FAR_HALF,
             -FAR_HALF, -FAR_HALF, FAR_HALF,
             -NEAR_HALF, -NEAR_HALF, -FAR_HALF);
}
