/* CalculateGrid__25AglPostProcScreenWarpBase -- 1224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the grid of points for the warp over the screen. The points on the border keep
 * their place in the picture; those inside read the picture a little off, by a cosine
 * across and a sine down that move with time.
 */

/* Absolute value as the engine's math library takes it: retail never moves code across it. */
static __inline__ float EeAbs(float x)
{
    float r;

    __asm__ __volatile__("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

typedef struct AVec2 {
    float x;
    float y;
} AVec2;

typedef struct AglGlobals {
    char pad_00[4];
    unsigned short width;                   /* 0x04 */
    unsigned short height;                  /* 0x06 */
} AglGlobals;

typedef struct GridVertex {
    float x, y, z;
    float u, v;
} GridVertex;

typedef struct AglPostProcScreenWarpBase {
    char pad_00[0x18];
    GridVertex vertices[0x100];             /* 0x0018 */
    char pad_1418[0x1651 - 0x1418];
    unsigned char gridX;                    /* 0x1651 */
    unsigned char gridY;                    /* 0x1652 */
    unsigned short indexCount;              /* 0x1654 */
    AVec2 amplitude;                        /* 0x1658 */
    AVec2 frequency;                        /* 0x1660 */
    char pad_1668[8];
    AVec2 verts[4];                         /* 0x1670 */
} AglPostProcScreenWarpBase;

typedef struct Ape {
    char pad_00[0x10];
    float time;                             /* 0x10 */
} Ape;

extern AglGlobals gaglGlobals;
extern Ape *Inst__3Ape(void);

/* A truth value kept in one byte. */
typedef struct Bool {
    unsigned char value;                    /* 0x00 */
} Bool;

static __inline__ Bool NearlyEqual(float a, float b)
{
    Bool near;

    near.value = EeAbs(a - b) < 1e-5f;
    return near;
}

/* The angle brought into the range from -pi to pi. */
static __inline__ float WrapAngle(float a)
{
    float half = -3.14159265f;
    float turns;

    if (a >= 0.0f) {
        half = 3.14159265f;
    }
    a += half;
    turns = a * 0.159154943f;
    turns = (int)turns;
    a -= turns * 6.28318531f;
    a -= half;
    return a;
}

static __inline__ float FastSin(float a)
{
    float linear = 1.27323954f;
    float square = -0.4052847f;
    float magnitude = EeAbs(a);
    float y = a * linear + a * square * magnitude;
    float smooth = 0.225f;

    return y + smooth * (y * EeAbs(y) - y);
}

static __inline__ float FastCos(float a)
{
    a += 1.57079633f;
    if (a > 3.14159265f) {
        a -= 6.28318531f;
    }
    return FastSin(a);
}

void CalculateGrid__25AglPostProcScreenWarpBase(AglPostProcScreenWarpBase *self)
{
    float time = Inst__3Ape()->time;
    float left = self->verts[0].x;
    float top = self->verts[0].y;
    float right = self->verts[1].x;
    float bottom = self->verts[3].y;
    float u0 = left / gaglGlobals.width;
    float v0 = top / gaglGlobals.height;
    float u1 = right / gaglGlobals.width;
    float v1 = bottom / gaglGlobals.height;
    float stepX = (right - left) / self->gridX;
    float stepY = (bottom - top) / self->gridY;
    float stepU = (u1 - u0) / self->gridX;
    float stepV = (v1 - v0) / self->gridY;
    float amplitudeX = self->amplitude.x / self->gridX;
    float amplitudeY = self->amplitude.y / self->gridY;
    unsigned short index = 0;
    unsigned char row;
    unsigned char column;

    for (row = 0; row <= self->gridY; row++) {
        for (column = 0; column <= self->gridX; column++) {
            self->vertices[index].x = left + column * stepX;
            self->vertices[index].y = top + row * stepY;
            self->vertices[index].z = 0.0f;
            if (NearlyEqual(self->vertices[index].x, left).value
                || NearlyEqual(self->vertices[index].x, right).value
                || NearlyEqual(self->vertices[index].y, top).value
                || NearlyEqual(self->vertices[index].y, bottom).value) {
                self->vertices[index].u = u0 + column * stepU;
                self->vertices[index].v = v0 + row * stepV;
            } else {
                float x = self->vertices[index].x / gaglGlobals.width;
                float y = self->vertices[index].y / gaglGlobals.height;
                float a = x + y * 3.14159265f;
                float b = y + x * 3.14159265f;

                self->vertices[index].u = u0 + column * stepU + amplitudeX * FastCos(WrapAngle(a * time * self->frequency.x));
                self->vertices[index].v = v0 + row * stepV + amplitudeY * FastSin(WrapAngle(b * time * self->frequency.y));
            }
            index++;
        }
    }
}
