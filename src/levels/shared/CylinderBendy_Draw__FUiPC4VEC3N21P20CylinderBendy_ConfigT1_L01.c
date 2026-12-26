/* CylinderBendy_Draw__FUiPC4VEC3N21P20CylinderBendy_ConfigT1 -- 7004 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the side of a cylinder that is pulled out of its straight direction. The pull is
 * a vector whose length, multiplied by the stiffness and reduced by the rest length,
 * gives the bend, up to a maximum; a pull that is too short does not bend anything. Ring
 * after ring the axis turns further towards the opposite side of the pull, by one step of
 * the bend for each ring. The whole side is one triangle strip that takes the pairs of
 * rings one after the other. The radius is blended from the start value towards the end
 * value; the steps are counted for one segment more than there are, so the last ring
 * stops one step before the end radius and the full length. The texture is a disc: the
 * offset from its centre grows with the square of the progress along the cylinder. From
 * the first fading ring on, the alpha of the colour runs out towards the last ring. After
 * the drawing the turn angle and the texture scroll of the configuration advance and
 * wrap, and the centre of the last ring is stored in it. Nothing is drawn with fewer than
 * 3 or more than 32 sides, or without rings. As in the retail code, every point of a ring is stored twice: first with the
 * cosine part of its offset from the axis alone, then complete. The first store is never
 * read.
 *
 * The two functions that follow age the decals of a group, remove the dead ones, color and
 * size the others along a ramp and write their quads. As in the retail code, the position
 * of a decal that follows an object is stored back in its stack copy after the move and
 * never read there. A decal whose object is no longer active is detached from it, and in
 * that frame its six vertices are counted but not written. The second of the two functions
 * converts each texture coordinate twice, also for the decals that it then removes.
 *
 * Adapted from rac-sac-decomp src/levels/shared/EmitParticles__FiPC19DEBRIS_PlaneEmitteriff_L03.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC4 row[4]; } MATRIX4;

/* One key of a color and size ramp, with the slopes up to the next key. */
typedef struct DECAL_Key {
    float start;                            /* 0x00 */
    unsigned int color;                     /* 0x04 */
    float size;                             /* 0x08 */
    float end;                              /* 0x0C */
    float sizeSlope;                        /* 0x10 */
    float redSlope;                         /* 0x14 */
    float greenSlope;                       /* 0x18 */
    float blueSlope;                        /* 0x1C */
    float alphaSlope;                       /* 0x20 */
} DECAL_Key;

typedef struct DECAL_Config {
    char pad_00[0x10];
    const DECAL_Key *keys;                  /* 0x10 */
} DECAL_Config;

typedef struct Moby {
    MATRIX4 mtx;                            /* 0x00 */
    char pad_40[0x24];
    unsigned int flags;                     /* 0x64 */
} Moby;

typedef struct DECAL_CSRampParticle {
    float time;                             /* 0x00 */
    float rate;                             /* 0x04 */
    const DECAL_Config *config;             /* 0x08 */
    int key;                                /* 0x0C */
    VEC3 frame[3];                          /* 0x10, position and both axes */
    const Moby *parent;                     /* 0x34 */
} DECAL_CSRampParticle;

typedef struct DECAL_CSUVRampParticle {
    float time;                             /* 0x00 */
    float rate;                             /* 0x04 */
    const DECAL_Config *config;             /* 0x08 */
    int key;                                /* 0x0C */
    VEC3 frame[3];                          /* 0x10, position and both axes */
    const Moby *parent;                     /* 0x34 */
    float u0, v0, u1, v1;                   /* 0x38 */
} DECAL_CSUVRampParticle;

/* One vertex of the stream that the renderers of flat particles fill. */
typedef struct DECAL_Vertex {
    unsigned int uv;                        /* 0x00 */
    unsigned int color;                     /* 0x04 */
    float x, y, z;                          /* 0x08 */
} DECAL_Vertex;

/* One block of a particle group; the group itself is the list head. */
typedef struct PAR_Block {
    struct PAR_Block *prev;                 /* 0x00 */
    struct PAR_Block *next;                 /* 0x04 */
    void *parts;                            /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
} PAR_Block;

typedef struct CylinderBendy_Config {
    float startRadius;              /* 0x00 */
    float endRadius;                /* 0x04 */
    float length;                   /* 0x08 */
    unsigned int segments;          /* 0x0C: rings along the cylinder */
    float spinSpeed;                /* 0x10 */
    float spin;                     /* 0x14: angle of the first side */
    int scrollSpeed;                /* 0x18 */
    int scroll;                     /* 0x1C */
    unsigned int sides;             /* 0x20 */
    float stiffness;                /* 0x24 */
    float maxBend;                  /* 0x28 */
    float restLength;               /* 0x2C */
    unsigned int fadeStart;         /* 0x30: first ring that fades */
    unsigned int color;             /* 0x34 */
    VEC3 end;                       /* 0x38: centre of the last ring */
} CylinderBendy_Config;

struct ExtMaterial;

typedef struct CylinderVertex {
    unsigned int uv;                /* 0x00: u in the low half, v in the high half */
    unsigned int color;             /* 0x04 */
    VEC3 pos;                       /* 0x08 */
} CylinderVertex;

typedef struct Bool {
    unsigned char value;
} Bool;

extern const VEC3 g_zeroVec3;

extern unsigned int DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(unsigned int material, int format);
extern unsigned int DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(unsigned int material, int type);
extern char *_DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(int count, unsigned int material, const struct ExtMaterial *ext);
extern float sqrtf(float x);
extern float cosf(float x);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

/* Leaves the output alone when the vector is too short. */
static __inline__ void Normalize(VEC3 *out, const VEC3 *v)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSquared < 9.5367432e-07f)) {
        float inverse = 1.0f / sqrtf(lengthSquared);

        out->x = v->x * inverse;
        out->y = v->y * inverse;
        out->z = v->z * inverse;
    }
}

/* The same, and returns the length the vector had, or zero when it is too short. */
static __inline__ float NormalizeLength(VEC3 *out, const VEC3 *v)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float inverse;

    if (lengthSquared < 9.5367432e-07f)
        return 0.0f;
    length = sqrtf(lengthSquared);
    inverse = 1.0f / length;
    out->x = v->x * inverse;
    out->y = v->y * inverse;
    out->z = v->z * inverse;
    return length;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void AddScaledTo(VEC3 *v, const VEC3 *b, float s)
{
    v->x += b->x * s;
    v->y += b->y * s;
    v->z += b->z * s;
}

static __inline__ Bool IsNearZero(float x)
{
    Bool result;

    result.value = __builtin_fabsf(x) <= 0.00001f;
    return result;
}

/* The sine and the cosine of an angle of -pi .. pi. */
static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    *sine = s;
    *cosine = c;
}

/* Brings a value that left a cyclic range back in at the other end; returns the new value. */
static __inline__ float WrapFloat(float *value, float low, float high)
{
    float x = *value;

    if (x < low)
        x = *value = high - (low - x);
    else if (x > high)
        x = *value = low + (x - high);
    return x;
}

static __inline__ int WrapInt(int *value, int low, int high)
{
    int x = *value;

    if (x < low) {
        x = high - (low - x);
        *value = x;
    } else if (x > high) {
        x = low + (x - high);
        *value = x;
    }
    return x;
}

/* Turns an offset from the centre of the texture, -0.5 .. 0.5, into a packed coordinate. */
static __inline__ unsigned int PackTexel(float x)
{
    return (unsigned int)((x + 0.5f) * 30583.0f);
}

void CylinderBendy_Draw__FUiPC4VEC3N21P20CylinderBendy_ConfigT1(unsigned int material, const VEC3 *start, const VEC3 *pull, const VEC3 *dir, CylinderBendy_Config *config, const VEC3 *reference)
{
    VEC3 ring[32 + 1];              /* the points of the previous ring */
    float cosines[32 + 1];
    float sines[32 + 1];
    VEC3 side, up, bend, pullDir, current;
    unsigned int count;
    CylinderVertex *vertices;
    float lowest, highest;
    float uStep, vStep, angleStep, segmentLength, angle, pullLength, amount, fadeStep;
    unsigned int corner, row, column;

#define PUT_VERTEX(VERTEX, UV, COLOR, POINT) \
    do { \
        CylinderVertex *out = (VERTEX); \
        out->uv = (UV); \
        out->color = (COLOR); \
        out->pos.x = (POINT).x; \
        out->pos.y = (POINT).y; \
        out->pos.z = (POINT).z; \
    } while (0)

    material = DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(material, 6), 0);
    if (config->sides < 3 || config->sides > 32)
        return;
    if (config->segments == 0)
        return;
    count = config->sides * 2 + 2;
    vertices = (CylinderVertex *)_DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(count * config->segments, material, 0);
    if (vertices == 0)
        return;
    uStep = 1.0f / (float)(config->sides + 1);
    vStep = 1.0f / (float)(config->segments + 1);
    angleStep = uStep * (2.0f * 3.1415927f);
    segmentLength = config->length * vStep;
    angle = config->spin;
    Cross(&side, reference, dir);
    Normalize(&side, &side);
    Cross(&up, dir, &side);
    Copy(&bend, &g_zeroVec3);
    Copy(&pullDir, pull);
    pullLength = NormalizeLength(&pullDir, &pullDir);
    amount = pullLength * config->stiffness - config->restLength;
    if (!IsNearZero(pullLength).value && amount > 0.0f) {
        if (config->maxBend < amount)
            amount = config->maxBend;
        AddScaledTo(&bend, &pullDir, -amount * vStep);
    }
    lowest = -3.1415927f;
    highest = 3.1415927f;
    Copy(&current, start);
    for (corner = 0; corner <= config->sides; corner++) {
        if (angle < lowest)
            angle = highest - (lowest - angle);
        else if (angle > highest)
            angle = lowest + (angle - highest);
        SinCos(angle, &sines[corner], &cosines[corner]);
        angle += angleStep;
        AddScaled(&ring[corner], &current, &side, cosines[corner] * config->startRadius);
        AddScaledTo(&ring[corner], &up, sines[corner] * config->startRadius);
    }
    fadeStep = 1.0f / ((float)(config->segments - config->fadeStart) + 1.0f);
    for (row = 1; row <= config->segments; row++) {
        float farOffset = (float)row * vStep;
        float nearOffset = (float)(row - 1) * vStep;
        float radius = (config->endRadius - config->startRadius) * farOffset + config->startRadius;
        VEC3 forward, left, normal, next;

        AddScaled(&forward, dir, &bend, (float)row);
        Normalize(&forward, &forward);
        Cross(&left, &up, &forward);
        Normalize(&left, &left);
        Cross(&normal, &forward, &left);
        AddScaled(&next, &current, &forward, segmentLength);
        farOffset *= farOffset;
        nearOffset *= nearOffset;
        for (column = 0; column <= config->sides; column++) {
            VEC3 point;
            unsigned int opposite = config->sides - column;

            AddScaled(&point, &next, &left, cosines[column] * radius);
            AddScaledTo(&point, &normal, sines[column] * radius);
            {
                unsigned int nearUV, farUV, nearColor, farColor;
                float sine, cosine;
                unsigned int u, alpha;

                sine = sines[opposite];
                u = PackTexel(nearOffset * 0.5f * sine);
                cosine = cosines[opposite];
                nearUV = u | (PackTexel(nearOffset * 0.5f * cosine) << 16);
                u = PackTexel(farOffset * 0.5f * sine);
                farUV = u | (PackTexel(farOffset * 0.5f * cosine) << 16);
                nearColor = farColor = config->color;
                alpha = config->color >> 24;
                if (row >= config->fadeStart) {
                    unsigned int nearAlpha = (unsigned int)((float)(config->segments - row + 1) * fadeStep * (float)alpha);
                    unsigned int farAlpha = (unsigned int)((float)(config->segments - row) * fadeStep * (float)alpha);

                    nearColor = (config->color & 0xFFFFFF) | (nearAlpha << 24);
                    farColor = (config->color & 0xFFFFFF) | (farAlpha << 24);
                }
                PUT_VERTEX(&vertices[column * 2], nearUV, nearColor, ring[column]);
                PUT_VERTEX(&vertices[column * 2 + 1], farUV, farColor, point);
            }
            Copy(&ring[column], &point);
        }
        vertices += count;
        Copy(&current, &next);
    }
    config->spin += config->spinSpeed;
    WrapFloat(&config->spin, -3.1415927f, 3.1415927f);
    config->scroll += config->scrollSpeed;
    WrapInt(&config->scroll, 0, 0xF0000);
    Copy(&config->end, &current);
}

extern void VEC_MulMat4Vec3ZeroWArray__FP4VEC3PC7MATRIX4PC4VEC3i(VEC3 *out, const MATRIX4 *m, const VEC3 *v, int count);

static __inline__ unsigned int PackColor(unsigned int red, unsigned int green, unsigned int blue, unsigned int alpha)
{
    unsigned int color = alpha << 24;

    color |= blue << 16;
    color |= green << 8;
    color |= red;
    return color;
}

static __inline__ void AddTo(VEC3 *v, const VEC3 *step)
{
    v->x += step->x;
    v->y += step->y;
    v->z += step->z;
}

static __inline__ int IsRemoved(const Moby *moby)
{
    return (moby->flags & 1) == 0;
}

/* Whether the object is removed or in one of the states that count as such. */
static __inline__ int IsInactive(const Moby *moby)
{
    int inactive = 0;

    if ((moby->flags & 0x2E) || IsRemoved(moby)) {
        inactive = 1;
    }
    return inactive;
}

#define SET_VERTEX(vertex, texel, tint, px, py, pz) \
    do { \
        DECAL_Vertex *at = vertex; \
        at->uv = texel; \
        at->color = tint; \
        at->x = px; \
        at->y = py; \
        at->z = pz; \
    } while (0)

/* The strip of four corners; the first and the last one are doubled to join the strips. */
#define PUT_STRIP(out) \
    do { \
        SET_VERTEX(&out[0], uv00, color, x00, y00, z00); \
        SET_VERTEX(&out[1], uv00, color, x00, y00, z00); \
        SET_VERTEX(&out[2], uv01, color, x01, y01, z01); \
        SET_VERTEX(&out[3], uv10, color, x10, y10, z10); \
        SET_VERTEX(&out[4], uv11, color, x11, y11, z11); \
        SET_VERTEX(&out[5], uv11, color, x11, y11, z11); \
    } while (0)

/* Writes the quad of a decal from its position and its two axes. */
static __inline__ void PutQuad(DECAL_Vertex *out, const VEC3 *frame, float size, unsigned int color,
    unsigned int uv00, unsigned int uv01, unsigned int uv10, unsigned int uv11)
{
    float sideX = frame[1].x * size;
    float sideY = frame[1].y * size;
    float sideZ = frame[1].z * size;
    float upX = frame[2].x * size;
    float upY = frame[2].y * size;
    float upZ = frame[2].z * size;
    float leftX = frame[0].x - sideX;
    float leftY = frame[0].y - sideY;
    float leftZ = frame[0].z - sideZ;
    float rightX = frame[0].x + sideX;
    float rightY = frame[0].y + sideY;
    float rightZ = frame[0].z + sideZ;
    float x00 = leftX - upX;
    float y00 = leftY - upY;
    float z00 = leftZ - upZ;
    float x01 = leftX + upX;
    float y01 = leftY + upY;
    float z01 = leftZ + upZ;
    float x10 = rightX - upX;
    float y10 = rightY - upY;
    float z10 = rightZ - upZ;
    float x11 = rightX + upX;
    float y11 = rightY + upY;
    float z11 = rightZ + upZ;

    PUT_STRIP(out);
}

/* The size and the color of a ramp at a moment. */
#define EVALUATE_KEY(key, moment, size, color) \
    { \
        float along = moment - key->start; \
        unsigned int base = key->color; \
        float red, green, blue, alpha; \
        size = key->size + key->sizeSlope * along; \
        red = (base & 0xFF) + key->redSlope * along; \
        green = ((base >> 8) & 0xFF) + key->greenSlope * along; \
        blue = ((base >> 16) & 0xFF) + key->blueSlope * along; \
        alpha = ((base >> 24) & 0xFF) + key->alphaSlope * along; \
        color = PackColor((int)red, (int)green, (int)blue, (int)alpha); \
    }

/* Draws the decals that show the whole texture. */
static int func_L01_13C3E0(DECAL_Vertex *vertices, int maxVertices, PAR_Block *group, const void *context)
{
    DECAL_Vertex *next = vertices;
    DECAL_Vertex *limit = vertices + maxVertices;
    PAR_Block *block;

    for (block = group->next; block != group; block = block->next) {
        int room = limit - next;
        DECAL_CSRampParticle *first;
        DECAL_CSRampParticle *end;
        DECAL_CSRampParticle *p;

        if (room < block->count * 6) {
            block->count = room / 6;
            if (block->count == 0) {
                continue;
            }
        }
        first = (DECAL_CSRampParticle *)block->parts + block->first;
        end = first + block->count;
        p = first;
        do {
            unsigned int uv00 = 0;
            unsigned int uv01 = 0x80000000;
            unsigned int uv10 = 0x8000;
            unsigned int uv11 = 0x80008000;
            float time = p->time - p->rate;

            if (time < 0.0f) {
                if (p == first) {
                    first++;
                    p++;
                } else {
                    *p = *--end;
                }
            } else {
                const DECAL_Key *key;
                float moment, size;
                unsigned int color;
                const Moby *parent;

                p->time = time;
                key = &p->config->keys[p->key];
                moment = 1.0f - time;
                if (key->end < moment) {
                    p->key++;
                    key++;
                }
                EVALUATE_KEY(key, moment, size, color);
                parent = p->parent;
                if (parent != 0) {
                    if ((unsigned char)IsInactive(parent)) {
                        p->parent = 0;
                    } else {
                        VEC3 frame[3];

                        VEC_MulMat4Vec3ZeroWArray__FP4VEC3PC7MATRIX4PC4VEC3i(frame, &parent->mtx, p->frame, 3);
                        AddTo(&frame[0], (const VEC3 *)&parent->mtx.row[3]);
                        PutQuad(next, frame, size, color, uv00, uv01, uv10, uv11);
                    }
                } else {
                    PutQuad(next, p->frame, size, color, uv00, uv01, uv10, uv11);
                }
                next += 6;
                p++;
            }
        } while (p != end);
        block->count = end - first;
        block->first = first - (DECAL_CSRampParticle *)block->parts;
    }
    return next - vertices;
}

/* Draws the decals that show their own part of the texture. */
static int func_L01_13CA70(DECAL_Vertex *vertices, int maxVertices, PAR_Block *group, const void *context)
{
    DECAL_Vertex *next = vertices;
    DECAL_Vertex *limit = vertices + maxVertices;
    PAR_Block *block;

    for (block = group->next; block != group; block = block->next) {
        int room = limit - next;
        DECAL_CSUVRampParticle *first;
        DECAL_CSUVRampParticle *end;
        DECAL_CSUVRampParticle *p;

        if (room < block->count * 6) {
            block->count = room / 6;
            if (block->count == 0) {
                continue;
            }
        }
        first = (DECAL_CSUVRampParticle *)block->parts + block->first;
        end = first + block->count;
        p = first;
        do {
            unsigned int uv00 = (unsigned int)p->u0 | ((unsigned int)p->v0 << 16);
            unsigned int uv01 = (unsigned int)p->u0 | ((unsigned int)p->v1 << 16);
            unsigned int uv10 = (unsigned int)p->u1 | ((unsigned int)p->v0 << 16);
            unsigned int uv11 = (unsigned int)p->u1 | ((unsigned int)p->v1 << 16);
            float time = p->time - p->rate;

            if (time < 0.0f) {
                if (p == first) {
                    first++;
                    p++;
                } else {
                    *p = *--end;
                }
            } else {
                const DECAL_Key *key;
                float moment, size;
                unsigned int color;
                const Moby *parent;

                p->time = time;
                key = &p->config->keys[p->key];
                moment = 1.0f - time;
                if (key->end < moment) {
                    p->key++;
                    key++;
                }
                EVALUATE_KEY(key, moment, size, color);
                parent = p->parent;
                if (parent != 0) {
                    if ((unsigned char)IsInactive(parent)) {
                        p->parent = 0;
                    } else {
                        VEC3 frame[3];

                        VEC_MulMat4Vec3ZeroWArray__FP4VEC3PC7MATRIX4PC4VEC3i(frame, &parent->mtx, p->frame, 3);
                        AddTo(&frame[0], (const VEC3 *)&parent->mtx.row[3]);
                        PutQuad(next, frame, size, color, uv00, uv01, uv10, uv11);
                    }
                } else {
                    PutQuad(next, p->frame, size, color, uv00, uv01, uv10, uv11);
                }
                next += 6;
                p++;
            }
        } while (p != end);
        block->count = end - first;
        block->first = first - (DECAL_CSUVRampParticle *)block->parts;
    }
    return next - vertices;
}
