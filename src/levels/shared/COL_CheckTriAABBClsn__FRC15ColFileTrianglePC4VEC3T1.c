/* COL_CheckTriAABBClsn__FRC15ColFileTrianglePC4VEC3T1 -- 4552 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests a collision triangle against an axis aligned box: first by the outcodes
 * of its corners against the faces, bevelled edges and bevelled corners of the
 * box, then edge by edge, and last with the box diagonal along the normal.
 * The first corner is tested with a full mask, so its mask tests are always true: the
 * retail code itself still makes them in the bevelled corner pass. The start and end
 * written for the x and y axes of the diagonal are overwritten unread, and the retail
 * code itself does those stores too.
 */

typedef struct VEC3 {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
} VEC3;

typedef struct ColFileTriangle {
    unsigned short vtx[3]; /* 0x0 */
    char pad_6[2];
    VEC3 normal; /* 0x8 */
} ColFileTriangle;

typedef struct LineSegment {
    VEC3 start; /* 0x0 */
    VEC3 end;   /* 0xC */
    VEC3 dir;   /* 0x18 */
} LineSegment;

typedef struct ColFile {
    char pad_0[8];
    VEC3 *verts; /* 0x8 */
} ColFile;

extern ColFile *D_L01_0027DEAC;

extern int COL_CheckSegmentAABBClsn__FRC11LineSegmentPC4VEC3T1(const LineSegment *seg, const VEC3 *min, const VEC3 *max);
extern int COL_CheckTriLineSegClsn__FRC15ColFileTriangleRC11LineSegmentPf(const ColFileTriangle *tri, const LineSegment *seg, float *out);

/* One bit pair per axis: below the minimum, above the maximum. */
#define CLASSIFY(value, low, high, below, above) \
    {                                            \
        float dist = (value);                    \
        if (dist < (low)) {                      \
            code |= (below);                     \
        } else if (dist > (high)) {              \
            code |= (above);                     \
        }                                        \
    }

/* The same for the planes the previous corners were all outside of. */
#define RECLASSIFY(value, low, high, below, above)         \
    if (mask & ((below) | (above))) {                      \
        if ((mask & (below)) && (value) < (low)) {         \
            code |= (below);                               \
        } else if ((mask & (above)) && (value) > (high)) { \
            code |= (above);                               \
        }                                                  \
    }

static __inline__ unsigned short FaceCode(const VEC3 *p, const VEC3 *min, const VEC3 *max)
{
    unsigned short code = 0;

    if (p->x < min->x) {
        code |= 0x1;
    } else if (p->x > max->x) {
        code |= 0x2;
    }
    if (p->y < min->y) {
        code |= 0x4;
    } else if (p->y > max->y) {
        code |= 0x8;
    }
    if (p->z < min->z) {
        code |= 0x10;
    } else if (p->z > max->z) {
        code |= 0x20;
    }
    return code;
}

static __inline__ unsigned short EdgeCode(const VEC3 *p, const VEC3 *min, const VEC3 *max, int mask)
{
    unsigned short code = 0;

    if (mask & 0x3) {
        CLASSIFY(p->x + p->y, min->x - min->y, max->x + max->y, 0x1, 0x2);
    }
    if (mask & 0xC) {
        CLASSIFY(p->x - p->y, min->x - min->y, max->x + max->y, 0x4, 0x8);
    }
    if (mask & 0x30) {
        CLASSIFY(p->x + p->z, min->x - min->z, max->x + max->z, 0x10, 0x20);
    }
    if (mask & 0xC0) {
        CLASSIFY(p->x - p->z, min->x - min->z, max->x + max->z, 0x40, 0x80);
    }
    if (mask & 0x300) {
        CLASSIFY(p->y + p->z, min->y - min->z, max->y + max->z, 0x100, 0x200);
    }
    if (mask & 0xC00) {
        CLASSIFY(p->y - p->z, min->y - min->z, max->y + max->z, 0x400, 0x800);
    }
    return code;
}

static __inline__ unsigned short EdgeCodeMasked(const VEC3 *p, const VEC3 *min, const VEC3 *max, unsigned short mask)
{
    unsigned short code = 0;

    RECLASSIFY(p->x + p->y, min->x - min->y, max->x + max->y, 0x1, 0x2);
    RECLASSIFY(p->x - p->y, min->x - min->y, max->x + max->y, 0x4, 0x8);
    RECLASSIFY(p->x + p->z, min->x - min->z, max->x + max->z, 0x10, 0x20);
    RECLASSIFY(p->x - p->z, min->x - min->z, max->x + max->z, 0x40, 0x80);
    RECLASSIFY(p->y + p->z, min->y - min->z, max->y + max->z, 0x100, 0x200);
    RECLASSIFY(p->y - p->z, min->y - min->z, max->y + max->z, 0x400, 0x800);
    return code;
}

static __inline__ unsigned short CornerCode(const VEC3 *p, const VEC3 *min, const VEC3 *max, int mask)
{
    unsigned short code = 0;

    if (mask & 0x3) {
        CLASSIFY(p->x + p->y + p->z, min->x - min->y - min->z, max->x + max->y + max->z, 0x1, 0x2);
    }
    if (mask & 0xC) {
        CLASSIFY(p->x + p->y - p->z, min->x - min->y - min->z, max->x + max->y + max->z, 0x4, 0x8);
    }
    if (mask & 0x30) {
        CLASSIFY(p->x - p->y + p->z, min->x - min->y - min->z, max->x + max->y + max->z, 0x10, 0x20);
    }
    if (mask & 0xC0) {
        CLASSIFY(p->x - p->y - p->z, min->x - min->y - min->z, max->x + max->y + max->z, 0x40, 0x80);
    }
    return code;
}

static __inline__ unsigned short CornerCodeMasked(const VEC3 *p, const VEC3 *min, const VEC3 *max, unsigned short mask)
{
    unsigned short code = 0;

    RECLASSIFY(p->x + p->y + p->z, min->x - min->y - min->z, max->x + max->y + max->z, 0x1, 0x2);
    RECLASSIFY(p->x + p->y - p->z, min->x - min->y - min->z, max->x + max->y + max->z, 0x4, 0x8);
    RECLASSIFY(p->x - p->y + p->z, min->x - min->y - min->z, max->x + max->y + max->z, 0x10, 0x20);
    RECLASSIFY(p->x - p->y - p->z, min->x - min->y - min->z, max->x + max->y + max->z, 0x40, 0x80);
    return code;
}

static __inline__ void SetPoint(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void CalcDir(LineSegment *seg)
{
    seg->dir.x = seg->end.x - seg->start.x;
    seg->dir.y = seg->end.y - seg->start.y;
    seg->dir.z = seg->end.z - seg->start.z;
}

int COL_CheckTriAABBClsn__FRC15ColFileTrianglePC4VEC3T1(const ColFileTriangle *tri, const VEC3 *min, const VEC3 *max)
{
    LineSegment seg;
    unsigned short code;
    unsigned short all;

    code = FaceCode(&D_L01_0027DEAC->verts[tri->vtx[0]], min, max);
    if (code == 0) {
        return 1;
    }
    all = code;
    code = FaceCode(&D_L01_0027DEAC->verts[tri->vtx[1]], min, max);
    if (code == 0) {
        return 1;
    }
    all &= code;
    code = FaceCode(&D_L01_0027DEAC->verts[tri->vtx[2]], min, max);
    if (code == 0) {
        return 1;
    }
    all &= code;
    if (all != 0) {
        return 0;
    }

    all = 0xFFF;
    all = EdgeCode(&D_L01_0027DEAC->verts[tri->vtx[0]], min, max, all);
    if (all != 0) {
        all = EdgeCodeMasked(&D_L01_0027DEAC->verts[tri->vtx[1]], min, max, all);
        if (all != 0) {
            all = EdgeCodeMasked(&D_L01_0027DEAC->verts[tri->vtx[2]], min, max, all);
            if (all != 0) {
                return 0;
            }
        }
    }

    all = 0xFFF;
    all = CornerCode(&D_L01_0027DEAC->verts[tri->vtx[0]], min, max, all);
    if (all != 0) {
        all = CornerCodeMasked(&D_L01_0027DEAC->verts[tri->vtx[1]], min, max, all);
        if (all != 0) {
            all = CornerCodeMasked(&D_L01_0027DEAC->verts[tri->vtx[2]], min, max, all);
            if (all != 0) {
                return 0;
            }
        }
    }

    SetPoint(&seg.start, &D_L01_0027DEAC->verts[tri->vtx[0]]);
    SetPoint(&seg.end, &D_L01_0027DEAC->verts[tri->vtx[1]]);
    CalcDir(&seg);
    if (COL_CheckSegmentAABBClsn__FRC11LineSegmentPC4VEC3T1(&seg, min, max)) {
        return 1;
    }
    SetPoint(&seg.end, &D_L01_0027DEAC->verts[tri->vtx[2]]);
    CalcDir(&seg);
    if (COL_CheckSegmentAABBClsn__FRC11LineSegmentPC4VEC3T1(&seg, min, max)) {
        return 1;
    }
    SetPoint(&seg.start, &D_L01_0027DEAC->verts[tri->vtx[1]]);
    CalcDir(&seg);
    if (COL_CheckSegmentAABBClsn__FRC11LineSegmentPC4VEC3T1(&seg, min, max)) {
        return 1;
    }

    /* All three axes go to the x components, as in the shipped game. */
    if (tri->normal.x >= 0.0f) {
        seg.start.x = max->x;
        seg.end.x = min->x;
    } else {
        seg.start.x = min->x;
        seg.end.x = max->x;
    }
    if (tri->normal.y >= 0.0f) {
        seg.start.x = max->y;
        seg.end.x = min->y;
    } else {
        seg.start.x = min->y;
        seg.end.x = max->y;
    }
    if (tri->normal.z >= 0.0f) {
        seg.start.x = max->z;
        seg.end.x = min->z;
    } else {
        seg.start.x = min->z;
        seg.end.x = max->z;
    }
    CalcDir(&seg);
    return COL_CheckTriLineSegClsn__FRC15ColFileTriangleRC11LineSegmentPf(tri, &seg, 0);
}
