/* OperaTicketManager_DrawFloatingText__Fv -- 1096 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the texts that float over the opera: each one rises from its place, or from its
 * place in the frame of the moby that carries it, is projected on the screen, shrinks
 * with its distance to the camera and fades out after a second. A text whose moby is
 * gone is taken back at once.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX4 { VEC3 left; float lw; VEC3 up; float uw; VEC3 at; float aw; VEC3 pos; float pw; } MATRIX4;
struct Moby;
typedef struct ApeGeomDef { char data[4]; } ApeGeomDef;

typedef struct MobyForm {
    int field_00;
    const ApeGeomDef *geom;         /* 0x04 */
    char pad_08[0xC];
    void *field_14;                 /* 0x14 */
    char pad_18[8];
    unsigned int id;                /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    int field_00;
    const MobyForm *forms;          /* 0x04 */
    int field_08;
    struct Moby *mobys;             /* 0x0C */
    char pad_10[0x20];
    unsigned int id;                /* 0x30 */
    char pad_34[8];
    unsigned int mobyCount;         /* 0x3C */
} MobyType;

typedef struct Moby {
    MATRIX4 mat;                    /* 0x00 */
    const MobyType *type;           /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char state;            /* 0x45 */
    unsigned char substate;         /* 0x46 */
    unsigned char field_47;
    char pad_48[0xC];
    void *data;                     /* 0x54 */
    void *vars;                     /* 0x58 */
    unsigned int group;             /* 0x5C */
    char pad_60[4];
    union {
        unsigned int flags;         /* 0x64 */
        struct { unsigned char low; } flagBytes;
    } u;
    char pad_68[8];
    float timer;                    /* 0x70 */
    char pad_74[0xC];
} Moby;

extern float sqrtf(float x);
static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *v) { out->x = v->x; out->y = v->y; out->z = v->z; }
static __inline__ void Vec3AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s) { out->x = a->x + b->x * s; out->y = a->y + b->y * s; out->z = a->z + b->z * s; }

typedef struct DRAW_RenderContext {
    float m[4][4];                  /* 0x00 */
    char pad_40[0x30];
    VEC3 eye;                       /* 0x70 */
    char pad_7C[0x44];
    float centerX, centerY;         /* 0xC0 */
} DRAW_RenderContext;

typedef struct FloatingTextInfo {
    VEC3 pos;                       /* 0x00 */
    Moby *owner;                    /* 0x0C */
    float time;                     /* 0x10 */
    unsigned int color;             /* 0x14 */
    unsigned char active;           /* 0x18 */
} FloatingTextInfo;

typedef struct FloatingText {
    char text[0x40];                /* 0x00 */
    FloatingTextInfo info;          /* 0x40 */
} FloatingText;

extern FloatingText D_L18_0034D748[20];
extern const DRAW_RenderContext *DRAW_GetRenderContext__Fb(int offscreen);
extern void HUD_FontSetColor__FUi(unsigned int color);
extern void HUD_FontPrintCenterScaled__FssPCcff(short x, short y, const char *text, float scaleX, float scaleY);

static __inline__ unsigned int FadeAlpha(unsigned int color, float amount)
{
    int alpha = color >> 24;

    return (color & 0xFFFFFF) | (((int)(-alpha * amount) + alpha) << 24);
}

static __inline__ void TransformPoint(VEC3 *out, const MATRIX4 *m, const VEC3 *v)
{
    Vec3AddScaled(out, &m->pos, &m->left, v->x);
    Vec3AddScaled(out, out, &m->up, v->y);
    Vec3AddScaled(out, out, &m->at, v->z);
}

static __inline__ float DistanceXZ(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return sqrtf(dx * dx + dz * dz);
}

static __inline__ float Lerp(const float *from, const float *to, float t)
{
    return (*to - *from) * t + *from;
}

void OperaTicketManager_DrawFloatingText__Fv(void)
{
    const DRAW_RenderContext *context = DRAW_GetRenderContext__Fb(0);
    float centerX = context->centerX;
    float centerY = context->centerY;
    float m00 = context->m[0][0];
    float m01 = context->m[0][1];
    float m03 = context->m[0][3];
    float m10 = context->m[1][0];
    float m11 = context->m[1][1];
    float m13 = context->m[1][3];
    float m20 = context->m[2][0];
    float m21 = context->m[2][1];
    float m23 = context->m[2][3];
    float m30 = context->m[3][0];
    float m31 = context->m[3][1];
    float m33 = context->m[3][3];
    
    unsigned int i;

    for (i = 0; i < 20; i++) {
        FloatingText *text = &D_L18_0034D748[i];
        unsigned int color;
        VEC3 pos;
        int x, y;

        if (!text->info.active)
            continue;
        if (text->info.owner && (text->info.owner->u.flags & 7) != 1)
            text->info.active = 0;
        text->info.time += 1.0f / 25.0f;
        if (text->info.time <= 0.0f)
            continue;
        text->info.pos.y += 1.0f / 25.0f;
        if (text->info.time > 1.5f)
            text->info.time = 1.5f;
        color = text->info.color;
        if (text->info.time > 1.0f)
            color = FadeAlpha(color, (text->info.time - 1.0f) * 2.0f);
        if (text->info.owner)
            TransformPoint(&pos, &text->info.owner->mat, &text->info.pos);
        else
            Vec3Copy(&pos, &text->info.pos);
        do {
            float sx = pos.x * m00 + pos.y * m10 + pos.z * m20 + m30;
            float sy = pos.x * m01 + pos.y * m11 + pos.z * m21 + m31;
            float w = pos.x * m03 + pos.y * m13 + pos.z * m23 + m33;
            float inv;

            if (w < 0.1f)
                goto hidden;
            inv = 1.0f / w; x = centerX + sx * inv; y = centerY + sy * inv;
        } while (0);
        x += 240;
        y += 136;
        {
            float distance = DistanceXZ(&context->eye, &pos);
            float far = 0.75f, near = 1.25f;
            float scale = Lerp(&near, &far, distance * (1.0f / 64.0f));

            HUD_FontSetColor__FUi(color);
            HUD_FontPrintCenterScaled__FssPCcff(x, y, text->text, scale, scale);
            HUD_FontSetColor__FUi(0xFFFFFFFF);
        }
    hidden:
        if (text->info.time >= 1.5f)
            text->info.active = 0;
    }
}
