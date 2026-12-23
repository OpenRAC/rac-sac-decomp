/* AddSACVertexToCmdBuffer__14DrawObjManagerPvUiPC7DrawObjP19AglPrimVertexWriter -- 2720 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Converts the vertices of a draw object from its packed source format to the
 * renderer's vertex layout. The 2D formats are scaled from the 480x272 layout
 * to the full screen or to the safe zone.
 */

typedef struct { unsigned char c[4]; } APERGBA;
typedef struct UV { float u, v; } UV;

typedef struct AglTexture {
    char pad_00[0x34];
    unsigned short width;                   /* 0x34 */
    unsigned short height;                  /* 0x36 */
} AglTexture;

typedef struct DrawObj {
    void *verts;                            /* 0x00 */
    AglTexture *texture;                    /* 0x04 */
    char pad_08[0x17];
    unsigned char format;                   /* 0x1F */
    struct {
        unsigned int f0 : 6;
        unsigned int fullScreen : 1;
        unsigned int rest : 25;
    } flags;                                /* 0x20 */
} DrawObj;

typedef struct AglVertex {
    float x, y, z;                          /* 0x00 */
    APERGBA color;                          /* 0x0C */
    UV uv;                                  /* 0x10 */
} AglVertex;

typedef struct AglPrimVertexWriter {
    AglVertex *cur;                         /* 0x00 */
    unsigned short unk_04;                  /* 0x04 */
    unsigned short count;                   /* 0x06 */
} AglPrimVertexWriter;

typedef struct AglGlobals {
    int unk_00;                             /* 0x00 */
    unsigned short width;                   /* 0x04 */
    unsigned short height;                  /* 0x06 */
} AglGlobals;

typedef struct DrawObjManagerRef {
    void *instance;                         /* 0x00 */
} DrawObjManagerRef;

/* The source formats, numbered as in DrawObj.format. */
typedef struct VertColorPosF { unsigned int color; float x, y, z; } VertColorPosF;
typedef struct VertUVPosS { unsigned short u, v; short x, y, z; } VertUVPosS;
typedef struct VertUVPosF { unsigned int uv; float x, y, z; } VertUVPosF;
typedef struct VertUVFPosF { float u, v; float x, y, z; } VertUVFPosF;
typedef struct VertUVColorPosS { unsigned int uv; unsigned int color; short x, y, z; } VertUVColorPosS;
typedef struct VertUVColorPosF { unsigned int uv; unsigned int color; float x, y, z; } VertUVColorPosF;
typedef struct VertUVFColorPosF { float u, v; unsigned int color; float x, y, z; } VertUVFColorPosF;
typedef struct VertColorPosS { unsigned int color; short x, y, z; } VertColorPosS;

extern const APERGBA _12ApeRGBAConst$WHITE;
extern AglGlobals gaglGlobals;
extern DrawObjManagerRef _14DrawObjManager$s_singletonInstance;
extern float GetSafeZoneLeftX__C14DrawObjManager(const void *self);
extern float GetSafeZoneTopY__C14DrawObjManager(const void *self);
extern float GetSafeZoneWidth__C14DrawObjManager(const void *self);
extern float GetSafeZoneHeight__C14DrawObjManager(const void *self);

static __inline__ float Scale(float value, float range, float size)
{
    return value / range * size;
}

static __inline__ void SetPos(AglPrimVertexWriter *self, float x, float y, float z)
{
    self->cur->x = x;
    self->cur->y = y;
    self->cur->z = z;
}

static __inline__ void SetUV(AglPrimVertexWriter *self, float u, float v)
{
    self->cur->uv.u = u;
    self->cur->uv.v = v;
}

static __inline__ void CopyColor(APERGBA *self, const APERGBA *other)
{
    self->c[0] = other->c[0];
    self->c[1] = other->c[1];
    self->c[2] = other->c[2];
    self->c[3] = other->c[3];
}

static __inline__ void SetColor(AglPrimVertexWriter *self, const APERGBA *color)
{
    CopyColor(&self->cur->color, color);
}

static __inline__ void SetColorPacked(AglPrimVertexWriter *self, unsigned int v)
{
    APERGBA c;

    c.c[0] = v;
    c.c[1] = v >> 8;
    c.c[2] = v >> 16;
    c.c[3] = v >> 24;
    CopyColor(&self->cur->color, &c);
}

static __inline__ void Next(AglPrimVertexWriter *self)
{
    self->cur++;
    self->count++;
}

#define MANAGER (_14DrawObjManager$s_singletonInstance.instance)

/* Places a vertex of the 480x272 layout on the whole screen or in the safe zone. */
#define PUT_POS_2D(w, vert)                                                   \
    if (obj->flags.fullScreen) {                                              \
        SetPos(w, Scale((vert).x, 480.0f, gaglGlobals.width),                 \
               Scale((vert).y, 272.0f, gaglGlobals.height), -1.0f);           \
    } else {                                                                  \
        float width = GetSafeZoneWidth__C14DrawObjManager(MANAGER);           \
        float left = GetSafeZoneLeftX__C14DrawObjManager(MANAGER);            \
        float x = (vert).x / 480.0f * width + left;                           \
        float height = GetSafeZoneHeight__C14DrawObjManager(MANAGER);         \
        float top = GetSafeZoneTopY__C14DrawObjManager(MANAGER);              \
        SetPos(w, x, (vert).y / 272.0f * height + top, -1.0f);                \
    }

void AddSACVertexToCmdBuffer__14DrawObjManagerPvUiPC7DrawObjP19AglPrimVertexWriter(
    void *verts, unsigned int count, const DrawObj *obj, AglPrimVertexWriter *writer)
{
    unsigned char format = obj->format;
    const AglTexture *texture = obj->texture;
    float texWidth = texture ? texture->width : 0.0f;
    float texHeight = texture ? texture->height : 0.0f;
    unsigned int i;

    for (i = 0; i < count; i++) {
        switch (format) {
        case 1:
            SetPos(writer, ((const VertColorPosF *)verts)[i].x, ((const VertColorPosF *)verts)[i].y, ((const VertColorPosF *)verts)[i].z);
            SetColorPacked(writer, ((const VertColorPosF *)verts)[i].color);
            break;
        case 2:
            SetPos(writer, ((const VertUVPosS *)verts)[i].x, ((const VertUVPosS *)verts)[i].y, ((const VertUVPosS *)verts)[i].z);
            SetUV(writer, ((const VertUVPosS *)verts)[i].u * (1.0f / 32767.0f), ((const VertUVPosS *)verts)[i].v * (1.0f / 32767.0f));
            SetColor(writer, &_12ApeRGBAConst$WHITE);
            break;
        case 3:
            SetPos(writer, ((const VertUVPosF *)verts)[i].x, ((const VertUVPosF *)verts)[i].y, ((const VertUVPosF *)verts)[i].z);
            SetUV(writer, (int)(((const VertUVPosF *)verts)[i].uv & 0xFFFF) * (1.0f / 32767.0f), (int)(((const VertUVPosF *)verts)[i].uv >> 16) * (1.0f / 32767.0f));
            SetColor(writer, &_12ApeRGBAConst$WHITE);
        /* fall through */
        case 4:
            SetPos(writer, ((const VertUVFPosF *)verts)[i].x, ((const VertUVFPosF *)verts)[i].y, ((const VertUVFPosF *)verts)[i].z);
            SetUV(writer, ((const VertUVFPosF *)verts)[i].u, ((const VertUVFPosF *)verts)[i].v);
            SetColor(writer, &_12ApeRGBAConst$WHITE);
            break;
        case 5:
            SetPos(writer, ((const VertUVColorPosS *)verts)[i].x, ((const VertUVColorPosS *)verts)[i].y, ((const VertUVColorPosS *)verts)[i].z);
            SetUV(writer, (int)(((const VertUVColorPosS *)verts)[i].uv & 0xFFFF) * (1.0f / 32767.0f), (int)(((const VertUVColorPosS *)verts)[i].uv >> 16) * (1.0f / 32767.0f));
            SetColorPacked(writer, ((const VertUVColorPosS *)verts)[i].color);
            break;
        case 6:
            SetPos(writer, ((const VertUVColorPosF *)verts)[i].x, ((const VertUVColorPosF *)verts)[i].y, ((const VertUVColorPosF *)verts)[i].z);
            SetUV(writer, (int)(((const VertUVColorPosF *)verts)[i].uv & 0xFFFF) * (1.0f / 32767.0f), (int)(((const VertUVColorPosF *)verts)[i].uv >> 16) * (1.0f / 32767.0f));
            SetColorPacked(writer, ((const VertUVColorPosF *)verts)[i].color);
            break;
        case 7:
            SetPos(writer, ((const VertUVFColorPosF *)verts)[i].x, ((const VertUVFColorPosF *)verts)[i].y, ((const VertUVFColorPosF *)verts)[i].z);
            SetUV(writer, ((const VertUVFColorPosF *)verts)[i].u, ((const VertUVFColorPosF *)verts)[i].v);
            SetColorPacked(writer, ((const VertUVFColorPosF *)verts)[i].color);
            break;
        case 8:
            PUT_POS_2D(writer, ((const VertColorPosS *)verts)[i])
            SetColorPacked(writer, ((const VertColorPosS *)verts)[i].color);
            break;
        case 9:
            PUT_POS_2D(writer, ((const VertUVPosS *)verts)[i])
            SetUV(writer, ((const VertUVPosS *)verts)[i].u / texWidth, ((const VertUVPosS *)verts)[i].v / texHeight);
            SetColor(writer, &_12ApeRGBAConst$WHITE);
            break;
        case 10:
            PUT_POS_2D(writer, ((const VertUVColorPosS *)verts)[i])
            SetUV(writer, (((const VertUVColorPosS *)verts)[i].uv & 0xFFFF) / texWidth,
                  ((((const VertUVColorPosS *)verts)[i].uv >> 16) & 0xFFFF) / texHeight);
            SetColorPacked(writer, ((const VertUVColorPosS *)verts)[i].color);
            break;
        }
        Next(writer);
    }
}
