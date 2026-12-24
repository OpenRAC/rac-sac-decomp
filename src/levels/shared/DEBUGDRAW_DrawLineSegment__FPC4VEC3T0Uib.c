/* DEBUGDRAW_DrawLineSegment__FPC4VEC3T0Uib -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a debug line segment between two three-component points. The end
 * points are copied into aligned vectors and the colour is unpacked, but nothing
 * is drawn: the retail code computes these values and never reads them.
 */

typedef struct { float x, y, z; } VEC3;

typedef unsigned int quad __attribute__((mode(TI)));

typedef union {
    quad q;
    struct { float x, y, z; } f;
} AVEC3;

typedef struct { unsigned char c[4]; } APERGBA;

extern void SetARGB__7ApeRGBAUi(APERGBA *colour, unsigned int argb);

static __inline__ void SetVec(AVEC3 *out, const VEC3 *in)
{
    AVEC3 v;

    v.f.x = in->x;
    v.f.y = in->y;
    v.f.z = in->z;
    out->q = v.q;
}

void DEBUGDRAW_DrawLineSegment__FPC4VEC3T0Uib(const VEC3 *start,
                                             const VEC3 *end,
                                             unsigned int color,
                                             int flag)
{
    AVEC3 from;

    SetVec(&from, start);
    {
        AVEC3 to;

        SetVec(&to, end);
        {
            APERGBA rgba;

            SetARGB__7ApeRGBAUi(&rgba, color);
        }
    }
}
