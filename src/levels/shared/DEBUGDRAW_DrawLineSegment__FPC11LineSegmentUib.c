/* DEBUGDRAW_DrawLineSegment__FPC11LineSegmentUib -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Converts the ends and the colour of a debug line. The drawing itself is
 * compiled out: the two vectors, with their unset w, and the colour are never read.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef union AVec3 {
    u128 q;
    struct {
        float x;
        float y;
        float z;
        float w;
    } f;
} AVec3;

typedef struct LineSegment {
    VEC3 start;   /* 0x00 */
    VEC3 end;     /* 0x0C */
} LineSegment;

typedef struct ApeRGBA {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
} ApeRGBA;

extern void SetARGB__7ApeRGBAUi(ApeRGBA *self, unsigned int argb);

static __inline__ void Set(AVec3 *self, float x, float y, float z)
{
    self->f.x = x;
    self->f.y = y;
    self->f.z = z;
}

/* Widens a VEC3 to the aligned vector; w stays unset. */
static __inline__ void ToAVec3(AVec3 *out, const VEC3 *v)
{
    AVec3 wide;

    Set(&wide, v->x, v->y, v->z);
    out->q = wide.q;
}

void DEBUGDRAW_DrawLineSegment__FPC11LineSegmentUib(const LineSegment *segment, unsigned int color,
                                                    unsigned char depthTest)
{
    AVec3 start;

    ToAVec3(&start, &segment->start);
    {
        AVec3 end;

        ToAVec3(&end, &segment->end);
        {
            ApeRGBA rgba;

            SetARGB__7ApeRGBAUi(&rgba, color);
        }
    }
}
