/* func_L01_115968 -- 720 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the vertices of a unit sphere as one triangle strip: 14 bands of 8 segments,
 * joined by degenerate vertices. The retail copies the angle terms of a band twice before
 * it steps them, once for the step and once for the band.
 */

typedef struct SphereVertex {
    short x, y, z;
} SphereVertex;

extern SphereVertex *D_L01_0026CB90;
extern int D_L01_0026CB94;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ void SetVertex(SphereVertex *vertex, float x, float y, float z)
{
    int fixedX = (int)(x * 32767.0f);
    int fixedY = (int)(y * 32767.0f);
    int fixedZ = (int)(z * 32767.0f);

    vertex->x = fixedX;
    vertex->y = fixedY;
    vertex->z = fixedZ;
}

static __inline__ float SinFromCos(float c)
{
    return sqrtf(1.0f - c * c);
}

void func_L01_115968(void)
{
    float bandSin, bandCos;
    float segmentSin, segmentCos;
    float startSin, startCos;
    float radius, z;
    SphereVertex *vertex;
    SphereVertex *end;

    D_L01_0026CB94 = 278;
    D_L01_0026CB90 = _Alloc__6ApeMemUi10ApeMemPooli(278 * sizeof(SphereVertex), 0, 16);
    bandCos = cosf(3.1415927f * (1.0f / 14.0f));
    bandSin = SinFromCos(bandCos);
    segmentCos = cosf(3.1415927f * (1.0f / 4.0f));
    segmentSin = SinFromCos(segmentCos);
    startCos = cosf(0.0f);
    startSin = SinFromCos(startCos);
    vertex = D_L01_0026CB90;
    end = vertex + D_L01_0026CB94;
    radius = startSin;
    z = startCos;
    while (1) {
        float lastRadius = radius;
        float lastZ = z;
        float oldRadius = lastRadius;
        float oldZ = lastZ;
        float x0, y0, x1, y1;
        SphereVertex *bandEnd;

        z = bandCos * lastZ - bandSin * lastRadius;
        radius = bandCos * lastRadius + bandSin * lastZ;
        x0 = oldRadius;
        y0 = 0.0f;
        x1 = radius;
        y1 = 0.0f;
        bandEnd = vertex + 16;
        do {
            float oldX0, oldX1;

            SetVertex(&vertex[0], x0, y0, oldZ);
            SetVertex(&vertex[1], x1, y1, z);
            vertex += 2;
            oldX0 = x0;
            x0 = segmentCos * oldX0 - segmentSin * y0;
            y0 = segmentCos * y0 + segmentSin * oldX0;
            oldX1 = x1;
            x1 = segmentCos * oldX1 - segmentSin * y1;
            y1 = segmentCos * y1 + segmentSin * oldX1;
        } while (vertex != bandEnd);
        SetVertex(&vertex[0], oldRadius, 0.0f, oldZ);
        SetVertex(&vertex[1], radius, 0.0f, z);
        vertex += 2;
        if (vertex == end)
            break;
        SetVertex(&vertex[0], radius, 0.0f, z);
        SetVertex(&vertex[1], radius, 0.0f, z);
        vertex += 2;
        if (vertex == end)
            break;
    }
}
