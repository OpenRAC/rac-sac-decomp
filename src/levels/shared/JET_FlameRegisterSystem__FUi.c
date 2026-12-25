/* JET_FlameRegisterSystem__FUi -- 1080 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the particle system of the jet flames, or returns the number of the equal system
 * that is registered already. The second routine updates and draws the flames that move with
 * their owner, brought into the world by the matrix of their group. The vertex
 * buffer only limits the number of particles there; the routine does not write to it.
 *
 * The second routine is adapted from rac-sac-decomp
 * src/levels/shared/InkDrip_Emit__FPC14InkDripEmitteri_L10.c.
 */

typedef struct VEC3 {
    float x;                                    /* 0x0 */
    float y;                                    /* 0x4 */
    float z;                                    /* 0x8 */
} VEC3;

typedef struct MATRIX4 {
    float m[4][4];                              /* 0x00 */
} MATRIX4;

/* The view of the frame: the projection matrix, then the culling limits. */
typedef struct DRAW_RenderContext {
    MATRIX4 projection;                         /* 0x00 */
    char pad_40[0x8C];
    float limitX;                               /* 0xCC */
    float limitY;                               /* 0xD0 */
    float scaleX;                               /* 0xD4 */
    float scaleY;                               /* 0xD8 */
} DRAW_RenderContext;

typedef struct PAR_UpdateAndTesselateContext {
    DRAW_RenderContext *render;                 /* 0x00 */
} PAR_UpdateAndTesselateContext;

/* One block of particles; the group itself is the head of the ring. */
typedef struct PAR_Group {
    struct PAR_Group *previous;                 /* 0x00 */
    struct PAR_Group *next;                     /* 0x04 */
    void *data;                                 /* 0x08 */
    unsigned short first;                       /* 0x0C */
    unsigned short count;                       /* 0x0E */
    unsigned short system;                      /* 0x10 */
    MATRIX4 *world;                             /* 0x14 */
} PAR_Group;

typedef struct PAR_System {
    int words[8];                               /* 0x00 */
} PAR_System;

extern unsigned int DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(unsigned int material, int format);
extern unsigned int DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(unsigned int material, int prim);
extern int D_L10_0014D188(void *vertices, int count, PAR_Group *group, const PAR_UpdateAndTesselateContext *context);
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
    PAR_System *system, unsigned int material,
    int (*update)(void *vertices, int count, PAR_Group *group, const PAR_UpdateAndTesselateContext *context),
    int size, int flags, int limit, void (*finish)(PAR_Group *group));
extern int PAR_FindSystemID__FPC10PAR_System(const PAR_System *system);
extern int PAR_RegisterSystem__FPC10PAR_System(const PAR_System *system);

static __inline__ int FindOrRegister(const PAR_System *system)
{
    int id = PAR_FindSystemID__FPC10PAR_System(system);

    if (id == -1)
        return PAR_RegisterSystem__FPC10PAR_System(system);
    return id;
}

int JET_FlameRegisterSystem__FUi(unsigned int material)
{
    PAR_System system;

    material = DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(material, 10);
    material = DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(material, 2);
    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
        &system, material, D_L10_0014D188, 0x28, 0, -1, 0);
    return FindOrRegister(&system);
}

/* A flame whose place on a straight line and whose size follow from the life it has left. */
typedef struct FlameParticle {
    float life;                                 /* 0x00 */
    float decay;                                /* 0x04 */
    VEC3 pos;                                   /* 0x08 */
    VEC3 velocity;                              /* 0x14 */
    unsigned int color;                         /* 0x20 */
    float size;                                 /* 0x24 */
} FlameParticle;

typedef struct FlameVertex {
    float words[4];                             /* 0x00 */
} FlameVertex;

extern float fabsf(float x);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC8MATRIX43PC7MATRIX4(MATRIX4 *out, const MATRIX4 *a, const MATRIX4 *b);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(const DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, int unused, float u0, float u1, float v0, float v1);

/* The view values that the particle loop keeps in local variables, for particles placed by a matrix. */
#define LOAD_VIEW(view, world) { \
    MATRIX4 matrix; \
    limitX = (view)->limitX; \
    limitY = (view)->limitY; \
    scaleX = (view)->scaleX; \
    scaleY = (view)->scaleY; \
    VEC_MultiplyMatrix4__FP7MATRIX4PC8MATRIX43PC7MATRIX4(&matrix, (world), &(view)->projection); \
    m00 = matrix.m[0][0]; \
    m01 = matrix.m[0][1]; \
    m03 = matrix.m[0][3]; \
    m10 = matrix.m[1][0]; \
    m11 = matrix.m[1][1]; \
    m13 = matrix.m[1][3]; \
    m20 = matrix.m[2][0]; \
    m21 = matrix.m[2][1]; \
    m23 = matrix.m[2][3]; \
    m30 = matrix.m[3][0]; \
    m31 = matrix.m[3][1]; \
    m33 = matrix.m[3][3]; \
}

static int func_L10_14D560(FlameVertex *vertices, int vertexCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    FlameVertex *vertexEnd = vertices + vertexCount;
    float limitX, limitY, scaleX, scaleY;
    float m00, m01, m03, m10, m11, m13, m20, m21, m23, m30, m31, m33;
    PAR_Group *node;

    {
        const DRAW_RenderContext *view = context->render;

        LOAD_VIEW(view, group->world)
    }
    for (node = group->next; node != group; node = node->next) {
        int room = vertexEnd - vertices;
        FlameParticle *p;
        FlameParticle *end;

        if (room < node->count * 2) {
            node->count = room / 2;
            if (node->count == 0)
                continue;
        }
        p = (FlameParticle *)node->data + node->first;
        end = p + node->count;
        do {
            float life = p->life;
            float px, py, pz, half;
            float x, y, w, inv, screenX, screenY, sx, sy, extentX, extentY;
            VEC3 pos;
            unsigned int color;

            if (life < 0.0f) {
                *p = *--end;
                continue;
            }
            px = p->pos.x + p->velocity.x * life;
            py = p->pos.y + p->velocity.y * life;
            pz = p->pos.z + p->velocity.z * life;
            half = p->size * (2.5f * life + -1.5625f * life * life);
            p->life = life - p->decay;
            /* Skip the card when it is behind the camera or completely off screen. */
            do {
                x = px * m00 + py * m10 + pz * m20 + m30;
                y = px * m01 + py * m11 + pz * m21 + m31;
                w = px * m03 + py * m13 + pz * m23 + m33;
                if (w < 0.1f) goto next;
                inv = 1.0f / w;
                screenX = x * inv;
                screenY = y * inv;
                sx = scaleX * (half * inv);
                sy = scaleY * (half * inv);
                extentX = fabsf(screenX) - sx;
                extentY = fabsf(screenY) - sy;
                if (limitX < extentX) goto next;
                if (limitY < extentY) goto next;
            } while (0);
            color = p->color;
            pos.x = px;
            pos.y = py;
            pos.z = pz;
            DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(0, &pos, PAR_GetSystemMaterial__Fi(group->system),
                half, half, color, 0, 0.0f, 1.0f, 0.0f, 1.0f);
next:
            p++;
        } while (p != end);
        node->count = end - ((FlameParticle *)node->data + node->first);
    }
    return 0;
}
