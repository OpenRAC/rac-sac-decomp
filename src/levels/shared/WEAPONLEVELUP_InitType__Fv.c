/* WEAPONLEVELUP_InitType__Fv -- 1556 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the two particle systems of the weapon upgrade effect and finds its sound. The second
 * function ages the glows of the upgrade for a frame and writes one turned card for each: colour
 * and size go from a first value to a second one, then to a third. The first and last corners
 * of a card are written twice, as in the retail code, to separate the cards in the strip.
 *
 * Adapted from rac-sac-decomp src/levels/08_snowboard/GENPAR_CrateSmokeOuterEmit__FiPC28GENPAR_CrateSmokeOuterConfigPC17GENPAR_ConeVolumePC4VEC3iff_L08.c.
 */

typedef struct { float x, y, z; } VEC3;

struct SOUND_ASSET_HANDLE;

/* The view of the frame: the projection matrix, then the culling limits. */
typedef struct DRAW_RenderContext {
    float m[4][4];                          /* 0x00 */
    float view[4][4];                       /* 0x40 */
    char pad_80[0x40];
    VEC3 front;                             /* 0xC0 */
    float limitX;                           /* 0xCC */
    float limitY;                           /* 0xD0 */
    float scaleX;                           /* 0xD4 */
    float scaleY;                           /* 0xD8 */
} DRAW_RenderContext;

typedef struct PAR_UpdateAndTesselateContext {
    DRAW_RenderContext *render;             /* 0x00 */
    unsigned short width;                   /* 0x04 */
    unsigned short height;                  /* 0x06 */
} PAR_UpdateAndTesselateContext;

/* One block of particles; the group itself is the head of the ring. */
typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short system;                  /* 0x10 */
} PAR_Group;

/* One corner of a card in the vertex buffer. */
typedef struct SpriteVertex {
    unsigned int uv;                        /* 0x00 */
    unsigned int color;                     /* 0x04 */
    short x, y, z;                          /* 0x08 */
} SpriteVertex;

typedef struct GlowParticle {
    float age;                              /* 0x00 */
    float middle;                           /* 0x04 */
    float life;                             /* 0x08 */
    VEC3 pos;                               /* 0x0C */
    unsigned int colors[3];                 /* 0x18 */
    float sizes[3];                         /* 0x24 */
    float cosA, sinA;                       /* 0x30 */
} GlowParticle;

extern int g_ParticleTextureHandles[];
extern int D_L01_00254100;
extern int D_L01_00254104;
extern struct SOUND_ASSET_HANDLE D_L01_002D7BF0;
extern const unsigned int D_L01_002944D0[];

extern float fabsf(float x);
extern unsigned int COLOR_Lerp__FUiUif(unsigned int from, unsigned int to, float amount);
extern int LevelUpBolt_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendMode(
    int layer, int texture, int zWrite, int colorKey, int bloom, int blend);
extern int func_L01_03C8A0(int layer, int texture, int zWrite, int colorKey, int bloom, int blend);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *handles, unsigned int bank,
    const unsigned int *ids, int count);

void WEAPONLEVELUP_InitType__Fv(void)
{
    D_L01_00254100 = LevelUpBolt_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendMode(
        0x1E, g_ParticleTextureHandles[8], 0, 0, 0, 3);
    D_L01_00254104 = func_L01_03C8A0(0x1F, g_ParticleTextureHandles[288], 0, 0, 0, 1);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&D_L01_002D7BF0, 0xAA2CD93E, D_L01_002944D0, 1);
}

/* The view values that the particle loop keeps in local variables. */
#define LOAD_FULL_VIEW(view) \
    centerX = (view)->front.x; \
    centerY = (view)->front.y; \
    centerZ = (view)->front.z; \
    limitX = (view)->limitX; \
    limitY = (view)->limitY; \
    scaleX = (view)->scaleX; \
    scaleY = (view)->scaleY; \
    m00 = (view)->m[0][0]; \
    m01 = (view)->m[0][1]; \
    m02 = (view)->m[0][2]; \
    m03 = (view)->m[0][3]; \
    m10 = (view)->m[1][0]; \
    m11 = (view)->m[1][1]; \
    m12 = (view)->m[1][2]; \
    m13 = (view)->m[1][3]; \
    m20 = (view)->m[2][0]; \
    m21 = (view)->m[2][1]; \
    m22 = (view)->m[2][2]; \
    m23 = (view)->m[2][3]; \
    m30 = (view)->m[3][0]; \
    m31 = (view)->m[3][1]; \
    m32 = (view)->m[3][2]; \
    m33 = (view)->m[3][3]

static __inline__ void SetSpriteVertex(SpriteVertex *v, unsigned int uv, unsigned int color, int x, int y, int z)
{
    do {
        v->uv = uv;
        v->color = color;
        v->x = x;
        v->y = y;
        v->z = z;
    } while (0);
}

static int func_L01_03C318(SpriteVertex *vertices, int vertexCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    SpriteVertex *v = vertices;
    SpriteVertex *vertexEnd = vertices + vertexCount;
    const DRAW_RenderContext *view = context->render;
    unsigned int width = context->width;
    unsigned int height = context->height << 16;
    unsigned int size = width | height;
    float centerX, centerY, centerZ, limitX, limitY, scaleX, scaleY;
    float m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33;
    PAR_Group *node;

    LOAD_FULL_VIEW(view);
    for (node = group->next; node != group; node = node->next) {
        GlowParticle *p, *end;

        /* Drop the particles whose cards do not fit in the rest of the buffer. */
        if (vertexEnd - v < node->count * 6) {
            node->count = (vertexEnd - v) / 6;
            if (node->count == 0)
                continue;
        }
        p = (GlowParticle *)node->data + node->first;
        end = p + node->count;
        do {
            float value = p->age + 1.0f;
            float px, py, pz, cosA, sinA;
            int x0, y0, x1, y1, x2, y2, x3, y3, depth;
            unsigned int color;

            /* The age turns into the share of the current half, then into the size it gives. */
            p->age = value;
            if (p->life <= value) {
                *p = *--end;
                continue;
            }
            if (p->middle <= value) {
                value -= p->middle;
                value /= p->life - p->middle;
                color = COLOR_Lerp__FUiUif(p->colors[1], p->colors[2], value);
                value *= p->sizes[2] - p->sizes[1];
                value += p->sizes[1];
            } else {
                value /= p->middle;
                color = COLOR_Lerp__FUiUif(p->colors[0], p->colors[1], value);
                value *= p->sizes[1] - p->sizes[0];
                value += p->sizes[0];
            }
            px = p->pos.x;
            py = p->pos.y;
            pz = p->pos.z;
            cosA = p->cosA;
            sinA = p->sinA;
            /* Skip the card when it is behind the camera or completely off screen. */
            do {
                float x = px * m00 + py * m10 + pz * m20 + m30;
                float y = px * m01 + py * m11 + pz * m21 + m31;
                float z = px * m02 + py * m12 + pz * m22 + m32;
                float w = px * m03 + py * m13 + pz * m23 + m33;
                float inv, scaled, relX, relY, relZ, screenX, screenY, screenZ, halfW, halfH, nearX, nearY;
                float cosW, sinW, cosH, sinH;

                if (w < 0.1f)
                    goto next;
                inv = 1.0f / w;
                relX = x * inv;
                relY = y * inv;
                relZ = z * inv;
                scaled = value * inv;
                halfW = scaleX * scaled;
                halfH = scaleY * scaled;
                cosW = cosA * halfW;
                sinW = sinA * halfW;
                sinH = sinA * halfH;
                cosH = cosA * halfH;
                screenX = centerX + relX;
                screenY = centerY + relY;
                screenZ = centerZ + relZ;
                nearX = fabsf(relX) - fabsf(cosW) - fabsf(sinW);
                nearY = fabsf(relY) - fabsf(sinH) - fabsf(cosH);
                x0 = (int)(screenX - cosW - sinW);
                y0 = (int)(screenY - sinH + cosH);
                x1 = (int)(screenX - cosW + sinW);
                y1 = (int)(screenY - sinH - cosH);
                x2 = (int)(screenX + cosW - sinW);
                y2 = (int)(screenY + sinH + cosH);
                x3 = (int)(screenX + cosW + sinW);
                y3 = (int)(screenY + sinH - cosH);
                depth = (int)screenZ;
                if (limitX < nearX || limitY < nearY)
                    goto next;
            } while (0);
            do {
                SetSpriteVertex(&v[0], 0, color, x0, y0, depth);
                SetSpriteVertex(&v[1], 0, color, x0, y0, depth);
                SetSpriteVertex(&v[2], height, color, x1, y1, depth);
                SetSpriteVertex(&v[3], width, color, x2, y2, depth);
                SetSpriteVertex(&v[4], size, color, x3, y3, depth);
                SetSpriteVertex(&v[5], size, color, x3, y3, depth);
            } while (0);
            v += 6;
next:
            p++;
        } while (p != end);
        node->count = end - ((GlowParticle *)node->data + node->first);
    }
    return v - vertices;
}
