/* DUST_EmitWaveInRing__FiUiPC16DUST_WaveEmitterPC4VEC3f -- 3736 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits a ring of smoke puffs around a point; each puff starts on the circle and moves outward in a random
 * direction, with every other property picked at random from the emitter's ranges. The unit also holds the
 * builder that turns a list of beam segments into camera-facing triangle strips.
 * The puff speed starts at zero, as in the retail code, and is always set again before it is used.
 * Adapted from rac-sac-decomp src/levels/23_qwark/DUST_EmitWaveInRing__FiUiPC16DUST_WaveEmitterPC4VEC3f_L23.c.
 */

typedef struct { float x, y, z; } VEC3;
extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);

typedef struct DUST_Config {
    float size0, size1;                     /* 0x00 */
    float start0, start1;                   /* 0x08 */
    float life0, life1;                     /* 0x10 */
    float speed0, speed1;                   /* 0x18 */
    float drag;                             /* 0x20 */
    float spin;                             /* 0x24 */
    union {
        unsigned int color;                 /* 0x28 */
        unsigned char channel[4];
    } tint;
} DUST_Config;

typedef struct DUST_WaveEmitter {
    float drag0, drag1;                     /* 0x00 */
    float delay0, delay1;                   /* 0x08 */
    float lift0, lift1;                     /* 0x10 */
    float rise0, rise1;                     /* 0x18 */
    const DUST_Config *config;              /* 0x20 */
} DUST_WaveEmitter;

typedef struct SMOKE_Particle {
    unsigned int color;                     /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    VEC3 vel;                               /* 0x10 */
    float time;                             /* 0x1C */
    float rate;                             /* 0x20 */
    float angle;                            /* 0x24 */
    float size0;                            /* 0x28 */
    float size1;                            /* 0x2C */
    float gravity;                          /* 0x30 */
    float spin;                             /* 0x34 */
    float drag;                             /* 0x38 */
    float delay;                            /* 0x3C */
    int alpha;                              /* 0x40 */
    float lift;                             /* 0x44 */
} SMOKE_Particle;

extern SMOKE_Particle *PAR_Emit__FPiii(int *count, int system, int wanted);

static __inline__ float RandRange(float min, float max)
{
    float range = max - min;

    return min + range * (rand() * 4.656613e-10f);
}

static __inline__ void VEC_AddScaled(VEC3 *dst, const VEC3 *a, const VEC3 *b, float scale)
{
    dst->x = a->x + b->x * scale;
    dst->y = a->y + b->y * scale;
    dst->z = a->z + b->z * scale;
}

void DUST_EmitWaveInRing__FiUiPC16DUST_WaveEmitterPC4VEC3f(int system, unsigned int wanted, const DUST_WaveEmitter *e,
    const VEC3 *center, float radius)
{
    VEC3 dir;
    int count;
    const DUST_Config *config = e->config;
    float speed = 0.0f;

    dir.y = 0.0f;
    while (wanted != 0) {
        SMOKE_Particle *parts = PAR_Emit__FPiii(&count, system, wanted);
        SMOKE_Particle *p;
        SMOKE_Particle *end;

        if (count == 0) {
            break;
        }
        end = parts + count;
        for (p = parts; p != end; p++) {
            float angle;

            p->color = config->tint.color;
            p->time = 0.0f;
            p->rate = 1.0f / (RandRange(config->life0, config->life1) * 50.0f);
            p->angle = RandRange(0.0f, 6.2831855f);
            p->size0 = RandRange(config->size0, config->size1);
            p->size1 = RandRange(config->start0, config->start1);
            p->spin = RandRange(0.0f, config->spin);
            p->gravity = config->drag;
            p->drag = RandRange(e->drag0, e->drag1);
            p->delay = RandRange(e->delay0, e->delay1);
            p->alpha = config->tint.channel[3];
            p->lift = RandRange(e->lift0, e->lift1);
            speed = RandRange(config->speed0, config->speed1);
            angle = 2.0f * (rand() * 4.656613e-10f) * 3.1415927f;
            dir.x = cosf(angle);
            dir.z = sinf(angle);
            p->vel.x = speed * dir.x;
            p->vel.z = speed * dir.z;
            p->vel.y = RandRange(e->rise0, e->rise1);
            VEC_AddScaled(&p->pos, center, &dir, radius);
        }
        wanted -= count;
    }
}

extern float sqrtf(float x);
extern unsigned int fptoui(float x);
extern void DISPLAY_ClipRayByFrustum__FPfT0PC4VEC3T2ff(float *tmin, float *tmax, const VEC3 *origin, const VEC3 *dir,
    float length, float radius);

typedef struct BeamVertex {
    float u, v;                             /* 0x00 */
    unsigned int color;                     /* 0x08 */
    float x, y, z;                          /* 0x0C */
} BeamVertex;

typedef struct BeamSegment {
    char pad_00[4];
    const VEC3 *from;                       /* 0x04 */
    const VEC3 *to;                         /* 0x08 */
    float scroll;                           /* 0x0C */
    char pad_10[0xC];
} BeamSegment;

typedef struct BeamConfig {
    float density;                          /* 0x00 */
    unsigned int edge_color;                /* 0x04 */
    unsigned int core_color;                /* 0x08 */
    float width;                            /* 0x0C */
    float core;                             /* 0x10 */
    float u_width;                          /* 0x14 */
    float u_scale;                          /* 0x18 */
    float v_scale;                          /* 0x1C */
    float scroll_speed;                     /* 0x20 */
} BeamConfig;

typedef struct BeamBlock {
    char pad_00[4];
    struct BeamBlock *next;                 /* 0x04 */
    BeamSegment *segments;                  /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
} BeamBlock;

typedef struct BeamGroup {
    BeamBlock head;                         /* 0x00 */
    char pad_10[4];
    BeamConfig *config;                     /* 0x14 */
    unsigned char hidden;                   /* 0x18 */
    unsigned char by_length;                /* 0x19 */
} BeamGroup;

typedef struct BeamCamera {
    char pad_00[0x70];
    VEC3 pos;                               /* 0x70 */
} BeamCamera;

typedef struct BeamView {
    const BeamCamera *camera;               /* 0x00 */
} BeamView;

static __inline__ void VEC_Sub(VEC3 *dst, const VEC3 *a, const VEC3 *b)
{
    dst->x = a->x - b->x;
    dst->y = a->y - b->y;
    dst->z = a->z - b->z;
}

static __inline__ float VEC_Normalize(VEC3 *dst, const VEC3 *src)
{
    float lensq;
    float len;
    float inv;

    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    lensq = dst->x * dst->x + dst->y * dst->y + dst->z * dst->z;
    if (lensq < 9.5367432e-07f) {
        return 0.0f;
    }
    len = sqrtf(lensq);
    inv = 1.0f / len;
    dst->x *= inv;
    dst->y *= inv;
    dst->z *= inv;
    return len;
}

static __inline__ const unsigned int *MaxUint(const unsigned int *a, const unsigned int *b)
{
    if (*b < *a) {
        return a;
    }
    return b;
}

/* Stores a value, raised to a minimum. */
static __inline__ void AssignAtLeast(unsigned int *n, unsigned int value, unsigned int low)
{
    *n = value;
    *n = *MaxUint(n, &low);
}

static __inline__ float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static __inline__ float LerpBetween(const float *a, const float *b, float t)
{
    return (*b - *a) * t + *a;
}

static __inline__ float ScaleAbout(float t, float center, float scale)
{
    return (t - center) * scale + center;
}

/* Finds the four corners of the strip between two points that faces the eye; skips the segment when it is seen end-on. */
#define CALC_CORNERS(from, to, eye, along, width, a, b, c, d) \
    do { \
        float fx = (from)->x, fy = (from)->y, fz = (from)->z; \
        float tx = (to)->x, ty = (to)->y, tz = (to)->z; \
        float ex = (eye)->x, ey = (eye)->y, ez = (eye)->z; \
        float ax = (along)->x, ay = (along)->y, az = (along)->z; \
        float rx = fx - ex; \
        float ry = fy - ey; \
        float rz = fz - ez; \
        float nx0 = ry * az - rz * ay; \
        float ny0 = rz * ax - rx * az; \
        float nz0 = rx * ay - ry * ax; \
        float lensq0 = nx0 * nx0 + ny0 * ny0 + nz0 * nz0; \
        float rx1, ry1, rz1, nx1, ny1, nz1, lensq1; \
        float sx0, sy0, sz0, sx1, sy1, sz1, scale0, scale1; \
        if (lensq0 < 9.5367432e-07f) { \
            goto next_segment; \
        } \
        rx1 = tx - ex; \
        ry1 = ty - ey; \
        rz1 = tz - ez; \
        nx1 = ry1 * az - rz1 * ay; \
        ny1 = rz1 * ax - rx1 * az; \
        nz1 = rx1 * ay - ry1 * ax; \
        lensq1 = nx1 * nx1 + ny1 * ny1 + nz1 * nz1; \
        if (lensq1 < 9.5367432e-07f) { \
            goto next_segment; \
        } \
        scale0 = (width) * (1.0f / sqrtf(lensq0)); \
        sx0 = nx0 * scale0; \
        sy0 = ny0 * scale0; \
        sz0 = nz0 * scale0; \
        scale1 = (width) * (1.0f / sqrtf(lensq1)); \
        sx1 = nx1 * scale1; \
        sy1 = ny1 * scale1; \
        sz1 = nz1 * scale1; \
        c##x = fx - sx0; \
        c##y = fy - sy0; \
        c##z = fz - sz0; \
        d##x = tx - sx1; \
        d##y = ty - sy1; \
        d##z = tz - sz1; \
        a##x = fx + sx0; \
        a##y = fy + sy0; \
        a##z = fz + sz0; \
        b##x = tx + sx1; \
        b##y = ty + sy1; \
        b##z = tz + sz1; \
    } while (0)

#define OFFSET_POINT(dst, src) \
    dst##x = src##x + ox; \
    dst##y = src##y + oy; \
    dst##z = src##z + oz

#define SET_VERTEX(vert, tu, tv, tint, p) \
    do { \
        BeamVertex *out = (vert); \
        out->u = tu; \
        out->v = tv; \
        out->color = tint; \
        out->x = p##x; \
        out->y = p##y; \
        out->z = p##z; \
    } while (0)

/* Builds the triangle strips of every visible beam segment; returns the number of vertices written. */
int func_L01_141DC0(BeamVertex *verts, int max, BeamGroup *group, const BeamView *view)
{
    BeamVertex *vert = verts;
    BeamVertex *limit = verts + max;
    BeamConfig *config;
    unsigned int edge_color, core_color;
    float half, core_half;
    int by_length;
    BeamBlock *block;

    if (group->hidden) {
        return 0;
    }
    config = group->config;
    edge_color = config->edge_color;
    core_color = config->core_color;
    half = config->width * 0.5f;
    core_half = half * config->core;
    by_length = group->by_length != 0;
    for (block = group->head.next; block != &group->head; block = block->next) {
        BeamSegment *seg = block->segments + block->first;
        BeamSegment *end = seg + block->count;
        float center = 0.5f;

        do {
            const VEC3 *from = seg->from;
            const VEC3 *to = seg->to;
            const VEC3 *eye = &view->camera->pos;
            VEC3 delta;
            VEC3 dir;
            VEC3 next;
            unsigned int steps;
            unsigned int per_step;
            float tmin, tmax;
            float len, step;
            float cax, cay, caz, cbx, cby, cbz, ccx, ccy, ccz, cdx, cdy, cdz;
            float eax, eay, eaz, ecx, ecy, ecz, ebx, eby, ebz, edx, edy, edz;
            float u0, u1, core_u0, core_u1;
            float t;
            unsigned int i;

            VEC_Sub(&delta, to, from);
            len = VEC_Normalize(&dir, &delta);
            AssignAtLeast(&steps, fptoui(config->density * len), 1);
            step = 1.0f / steps;
            VEC_AddScaled(&next, from, &delta, step);
            per_step = block->count * 10;
            if ((unsigned int)(limit - vert) < steps * per_step) {
                seg++;
                continue;
            }
            DISPLAY_ClipRayByFrustum__FPfT0PC4VEC3T2ff(&tmin, &tmax, from, &dir, len, config->width);
            if (tmin > tmax) {
                seg++;
                continue;
            }
            CALC_CORNERS(from, &next, eye, &delta, core_half, ca, cb, cc, cd);
            CALC_CORNERS(from, &next, eye, &delta, half, ea, eb, ec, ed);
            u0 = (to->x + to->z + to->y) * config->u_scale;
            u1 = u0 + config->u_width;
            core_u0 = LerpBetween(&u0, &u1, ScaleAbout(0.0f, center, config->core));
            core_u1 = LerpBetween(&u0, &u1, ScaleAbout(1.0f, center, config->core));
            if (by_length) {
                seg->scroll += config->scroll_speed * len;
            } else {
                seg->scroll += config->scroll_speed;
            }
            t = 0.0f;
            for (i = 0; i < steps; i++) {
                float ox = delta.x * t;
                float oy = delta.y * t;
                float oz = delta.z * t;
                float v0, v1;
                float peax, peay, peaz;
                float pebx, peby, pebz;
                float pecx, pecy, pecz;
                float pedx, pedy, pedz;
                float pcax, pcay, pcaz;
                float pcbx, pcby, pcbz;
                float pccx, pccy, pccz;
                float pcdx, pcdy, pcdz;

                OFFSET_POINT(pea, ea);
                OFFSET_POINT(peb, eb);
                OFFSET_POINT(pec, ec);
                OFFSET_POINT(ped, ed);
                OFFSET_POINT(pca, ca);
                OFFSET_POINT(pcb, cb);
                OFFSET_POINT(pcc, cc);
                OFFSET_POINT(pcd, cd);
                if (by_length) {
                    v0 = seg->scroll + Lerp(0.0f, config->v_scale * len, t);
                    v1 = seg->scroll + Lerp(0.0f, config->v_scale * len, t + step);
                } else {
                    v0 = seg->scroll + Lerp(0.0f, config->v_scale, t);
                    v1 = seg->scroll + Lerp(0.0f, config->v_scale, t + step);
                }
                SET_VERTEX(&vert[0], u0, v0, edge_color, pea);
                SET_VERTEX(&vert[1], u0, v0, edge_color, pea);
                SET_VERTEX(&vert[2], u0, v1, edge_color, peb);
                SET_VERTEX(&vert[3], core_u0, v0, core_color, pca);
                SET_VERTEX(&vert[4], core_u0, v1, core_color, pcb);
                SET_VERTEX(&vert[5], core_u1, v0, core_color, pcc);
                SET_VERTEX(&vert[6], core_u1, v1, core_color, pcd);
                SET_VERTEX(&vert[7], u1, v0, edge_color, pec);
                SET_VERTEX(&vert[8], u1, v1, edge_color, ped);
                SET_VERTEX(&vert[9], u1, v1, edge_color, ped);
                t += step;
                vert += 10;
            }
        next_segment:
            seg++;
        } while (seg != end);
        block->count = end - (block->segments + block->first);
    }
    return vert - verts;
}
