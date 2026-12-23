/* HoloLock_InitType__FP8MobyType -- 876 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the sounds of the holographic lock, then allocates and fills the vertex
 * list of its box: six faces that taper from a small back to a larger front.
 */

struct SOUND_ASSET_HANDLE;
struct MobyType;

typedef struct HoloVertex {
    unsigned int uv;        /* 0x00 */
    float x;                /* 0x04 */
    float y;                /* 0x08 */
    float z;                /* 0x0C */
} HoloVertex;

#define HOLO_VERTEX_COUNT 36
#define HOLO_BACK  0.275f
#define HOLO_FRONT 0.5f

extern struct SOUND_ASSET_HANDLE D_L13_0039DF88[];
extern const unsigned int D_L13_0029E090[];
extern HoloVertex *D_L13_0025EDB4;

extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *h,
    unsigned int id, const unsigned int *list, int count);
extern void *VRAM_Alloc__FUi(unsigned int size);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);

#define HOLO_SET_VERTEX(vertex, uvValue, xValue, yValue, zValue) \
    do {                                                         \
        HoloVertex *dst = (vertex);                              \
        dst->uv = (uvValue);                                     \
        dst->x = (xValue);                                       \
        dst->y = (yValue);                                       \
        dst->z = (zValue);                                       \
    } while (0)

/* Writes the six faces of the box, each one a strip of four corners. */
static __inline__ void HoloLock_BuildBox(HoloVertex *v)
{
    unsigned int uv00 = 0x00000000;
    unsigned int uv01 = 0x80000000;
    unsigned int uv10 = 0x00008000;
    unsigned int uv11 = 0x80008000;

    HOLO_SET_VERTEX(&v[0], uv00, HOLO_BACK, -HOLO_BACK, -HOLO_FRONT);
    HOLO_SET_VERTEX(&v[1], uv00, HOLO_BACK, -HOLO_BACK, -HOLO_FRONT);
    HOLO_SET_VERTEX(&v[2], uv01, HOLO_BACK, HOLO_BACK, -HOLO_FRONT);
    HOLO_SET_VERTEX(&v[3], uv10, HOLO_FRONT, -HOLO_FRONT, HOLO_FRONT);
    HOLO_SET_VERTEX(&v[4], uv11, HOLO_FRONT, HOLO_FRONT, HOLO_FRONT);
    HOLO_SET_VERTEX(&v[5], uv11, HOLO_FRONT, HOLO_FRONT, HOLO_FRONT);
    v += 6;

    HOLO_SET_VERTEX(&v[0], uv00, -HOLO_BACK, -HOLO_BACK, -HOLO_FRONT);
    HOLO_SET_VERTEX(&v[1], uv00, -HOLO_BACK, -HOLO_BACK, -HOLO_FRONT);
    HOLO_SET_VERTEX(&v[2], uv01, -HOLO_BACK, HOLO_BACK, -HOLO_FRONT);
    HOLO_SET_VERTEX(&v[3], uv10, -HOLO_FRONT, -HOLO_FRONT, HOLO_FRONT);
    HOLO_SET_VERTEX(&v[4], uv11, -HOLO_FRONT, HOLO_FRONT, HOLO_FRONT);
    HOLO_SET_VERTEX(&v[5], uv11, -HOLO_FRONT, HOLO_FRONT, HOLO_FRONT);
    v += 6;

    HOLO_SET_VERTEX(&v[0], uv00, -HOLO_FRONT, -HOLO_FRONT, HOLO_FRONT);
    HOLO_SET_VERTEX(&v[1], uv00, -HOLO_FRONT, -HOLO_FRONT, HOLO_FRONT);
    HOLO_SET_VERTEX(&v[2], uv01, -HOLO_FRONT, HOLO_FRONT, HOLO_FRONT);
    HOLO_SET_VERTEX(&v[3], uv10, HOLO_FRONT, -HOLO_FRONT, HOLO_FRONT);
    HOLO_SET_VERTEX(&v[4], uv11, HOLO_FRONT, HOLO_FRONT, HOLO_FRONT);
    HOLO_SET_VERTEX(&v[5], uv11, HOLO_FRONT, HOLO_FRONT, HOLO_FRONT);
    v += 6;

    HOLO_SET_VERTEX(&v[0], uv00, -HOLO_BACK, -HOLO_BACK, -HOLO_FRONT);
    HOLO_SET_VERTEX(&v[1], uv00, -HOLO_BACK, -HOLO_BACK, -HOLO_FRONT);
    HOLO_SET_VERTEX(&v[2], uv01, -HOLO_BACK, HOLO_BACK, -HOLO_FRONT);
    HOLO_SET_VERTEX(&v[3], uv10, HOLO_BACK, -HOLO_BACK, -HOLO_FRONT);
    HOLO_SET_VERTEX(&v[4], uv11, HOLO_BACK, HOLO_BACK, -HOLO_FRONT);
    HOLO_SET_VERTEX(&v[5], uv11, HOLO_BACK, HOLO_BACK, -HOLO_FRONT);
    v += 6;

    HOLO_SET_VERTEX(&v[0], uv00, HOLO_FRONT, HOLO_FRONT, HOLO_FRONT);
    HOLO_SET_VERTEX(&v[1], uv00, HOLO_FRONT, HOLO_FRONT, HOLO_FRONT);
    HOLO_SET_VERTEX(&v[2], uv01, HOLO_BACK, HOLO_BACK, -HOLO_FRONT);
    HOLO_SET_VERTEX(&v[3], uv10, -HOLO_FRONT, HOLO_FRONT, HOLO_FRONT);
    HOLO_SET_VERTEX(&v[4], uv11, -HOLO_BACK, HOLO_BACK, -HOLO_FRONT);
    HOLO_SET_VERTEX(&v[5], uv11, -HOLO_BACK, HOLO_BACK, -HOLO_FRONT);
    v += 6;

    HOLO_SET_VERTEX(&v[0], uv00, HOLO_FRONT, -HOLO_FRONT, HOLO_FRONT);
    HOLO_SET_VERTEX(&v[1], uv00, HOLO_FRONT, -HOLO_FRONT, HOLO_FRONT);
    HOLO_SET_VERTEX(&v[2], uv01, HOLO_BACK, -HOLO_BACK, -HOLO_FRONT);
    HOLO_SET_VERTEX(&v[3], uv10, -HOLO_FRONT, -HOLO_FRONT, HOLO_FRONT);
    HOLO_SET_VERTEX(&v[4], uv11, -HOLO_BACK, -HOLO_BACK, -HOLO_FRONT);
    HOLO_SET_VERTEX(&v[5], uv11, -HOLO_BACK, -HOLO_BACK, -HOLO_FRONT);
}

void HoloLock_InitType__FP8MobyType(struct MobyType *type)
{
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L13_0039DF88, 0x7766B1F5, D_L13_0029E090, 2);

    D_L13_0025EDB4 = VRAM_Alloc__FUi(HOLO_VERTEX_COUNT * sizeof(HoloVertex));
    if (D_L13_0025EDB4 == 0)
        D_L13_0025EDB4 = _Alloc__6ApeMemUi10ApeMemPooli(HOLO_VERTEX_COUNT * sizeof(HoloVertex), 0, 16);

    HoloLock_BuildBox(D_L13_0025EDB4);
}
