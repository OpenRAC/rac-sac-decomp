/* SparkSprite_EmitFast__FiPC4VEC3T1fffffUifii -- 996 bytes. LEVEL11.REL 0x17EB48 (2 placements).
 *
 * Not a match. Profile divpad:-O2 -G0.
 * First difference: body byte 0x21E; 33 of 249 words differ.
 * The emitter matches under the specialised profile; the mismatch is in the
 * second function, the group update and draw loop. This form hoists the
 * division constant out of the loops as retail does, but the node and end
 * pointers and the two hoisted constants land in swapped saved registers,
 * which ripples through the rest of the loop. Register allocation.
 *
 * Emits one sprite particle record for a spark system (positions, velocity,
 * texture window from the material size with optional flips, size, alpha
 * and scale values). The same unit also contains an unnamed update and draw
 * pass over particle groups.
 *
 * Reopen with the plain do-while form plus a source expression that makes
 * the pointer-difference division constant loop-invariant, for example by
 * computing the per-node element count through one local before the inner
 * loop. The plain form matched retail only with an extra hoisting flag,
 * which the pinned flags do not allow.
 */
typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    float age;                  /* 0x00 */
    float rate;                 /* 0x04 */
    VEC3 pos;                   /* 0x08 */
    VEC3 vel;                   /* 0x14 */
    unsigned int color;         /* 0x20 */
    float size0;                /* 0x24 */
    float size_delta;           /* 0x28 */
    float f2C;                  /* 0x2C */
    float f30;                  /* 0x30 */
    float fade;                 /* 0x34 */
    unsigned int uv0;           /* 0x38 */
    unsigned int uv1;           /* 0x3C */
} SparkRec;

typedef struct {
    float age;                  /* 0x00 */
    float rate;                 /* 0x04 */
    VEC3 pos;                   /* 0x08 */
    VEC3 vel;                   /* 0x14 */
    unsigned int color;         /* 0x20 */
    float size;                 /* 0x24 */
    float accel;                /* 0x28 */
} MoteRec;

typedef struct MoteGroup MoteGroup;
struct MoteGroup {
    char pad00[4];
    MoteGroup *next;            /* 0x04 */
    MoteRec *data;              /* 0x08 */
    unsigned short first;       /* 0x0C */
    unsigned short count;       /* 0x0E */
    unsigned short material;    /* 0x10 */
};

typedef struct {
    char pad[0x24A8];
    char flag;                  /* 0x24A8 */
    char pad24A9[3];
    float depth;                /* 0x24AC */
} DrawState;

typedef struct {
    char pad[0x20000];
    DrawState state;            /* 0x20000 */
} DrawObjManager;

extern SparkRec *PAR_Emit__FPiii(int *count, int system, int n);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void DRAW_GetTextureSize__FPiT0i(int *w, int *h, int tex);
extern void DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(void *rc, VEC3 *pos, unsigned int mat, float w, float h, unsigned int color, int a, float u0, float v0, float u1, float v1);
extern DrawObjManager *_14DrawObjManager$s_singletonInstance;

void SparkSprite_EmitFast__FiPC4VEC3T1fffffUifii(int system, VEC3 *pos, VEC3 *vel, float a, float b, float c, float d, float e, unsigned int color, float g, int flipU, int flipV)
{
    int n;
    int w;
    int h;
    SparkRec *r;
    unsigned int mat;
    int tw;
    int th;
    int u0;
    int u1;
    int v0;
    int v1;

    r = PAR_Emit__FPiii(&n, system, 1);
    if (n == 0) {
        return;
    }
    mat = PAR_GetSystemMaterial__Fi(system);
    DRAW_GetTextureSize__FPiT0i(&w, &h, mat >> 20);
    tw = w;
    th = h;
    if (flipU) {
        u0 = tw;
        u1 = 0;
    } else {
        u0 = 0;
        u1 = tw;
    }
    v0 = th;
    v1 = 0;
    if (!flipV) {
        v1 = th;
        v0 = 0;
    }
    r->age = 1.0f;
    r->rate = 1.0f / d;
    r->pos = *pos;
    r->vel = *vel;
    r->color = color & 0xFFFFFF;
    r->size0 = b;
    r->size_delta = a - b;
    r->f2C = c;
    r->f30 = g;
    r->fade = d / e * 255.9f;
    r->uv0 = u0 | (v0 << 16);
    r->uv1 = u1 | (v1 << 16);
}

int func_L11_17ED08(void *unused0, int unused1, MoteGroup *head)
{
    MoteGroup *node;
    MoteRec *e;
    MoteRec *end;
    VEC3 p;
    float t;
    float x;
    float y;
    float z;
    float size;

    {
        DrawState *st = &_14DrawObjManager$s_singletonInstance->state;

        st->flag = 1;
        st->depth = 70.0f;
    }
    for (node = head->next; node != head; node = node->next) {
        e = node->data + node->first;
        end = e + node->count;
        for (;;) {
            t = e->age;
            if (t < 0.0f) {
                end--;
                *e = *end;
            } else {
                e->age = t - e->rate;
                x = e->pos.x + e->vel.x * t;
                y = e->pos.y + e->vel.y * t + e->accel * t * t;
                z = e->pos.z + e->vel.z * t;
                size = e->size * t;
                p.x = x;
                p.y = y;
                p.z = z;
                DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(0, &p, PAR_GetSystemMaterial__Fi(head->material), size, size, e->color, 0, 0.0f, 1.0f, 0.0f, 1.0f);
                e++;
            }
            if (e == end) {
                node->count = end - (node->data + node->first);
                break;
            }
        }
    }
    _14DrawObjManager$s_singletonInstance->state.flag = 0;
    return 0;
}
