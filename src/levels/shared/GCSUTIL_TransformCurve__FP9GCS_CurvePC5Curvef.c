/* GCSUTIL_TransformCurve__FP9GCS_CurvePC5Curvef -- 1372 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the points of the list into the nodes and clears their last word.
 * For every segment it stores the length, its inverse, the length divided by
 * the scale and the running sum of those shares. The direction of an inner
 * node is the normalized line between its two neighbours; the end nodes use
 * their only segment, with fallbacks when points coincide. Finally each node
 * gets the change of direction to the next node times the inverse length, and
 * the path gets its total length.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/15_giant_clank_metalis/LEVEL_15_12F898.c.
 */

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Node {
    Vec3 pos;
    Vec3 dir;
    Vec3 bend;
    float start;
    float share;
    float length;
    float inverse;
    int extra;
} Node;

typedef struct Path {
    Node *nodes;
    int count;
    float length;
} Path;

typedef struct Line {
    int pad00;
    Vec4 *points;
    char pad08[0xC];
    unsigned short count;
} Line;

extern float sqrtf(float x);
extern void *memset(void *p, int value, int size);

static __inline__ void Copy(Vec3 *d, Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Set(Vec3 *d, float x, float y, float z)
{
    d->x = x;
    d->y = y;
    d->z = z;
}

static __inline__ void Scale(Vec3 *d, float x, float y, float z, float k)
{
    d->x = k * x;
    d->y = k * y;
    d->z = k * z;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

void GCSUTIL_TransformCurve__FP9GCS_CurvePC5Curvef(Path *path, Line *line, float scale)
{
    Node *nodes;
    Vec4 *points;
    Node *node;
    Node *last;
    int n;
    int i;
    float total;
    float at;
    float step;

    n = line->count;
    points = line->points;
    nodes = path->nodes;
    for (i = 0; i < n; i++) {
        Copy(&nodes[i].pos, &points[i]);
        memset(&nodes[i].extra, 0, sizeof(int));
    }
    step = 1.0f / scale;
    total = 0.0f;
    at = 0.0f;
    last = &nodes[n - 1];
    for (node = nodes; node != last; node++) {
        float ax;
        float ay;
        float az;
        float dx;
        float dy;
        float dz;
        float len2;
        float len;

        ax = node->pos.x;
        ay = node->pos.y;
        az = node->pos.z;
        dx = node[1].pos.x - ax;
        dy = node[1].pos.y - ay;
        dz = node[1].pos.z - az;
        len2 = dx * dx + dy * dy + dz * dz;
        node->start = at;
        if (len2 > 9.999999e-09f) {
            len = Sqrt(len2);
            node->length = len;
            node->inverse = 1.0f / len;
            node->share = len * step;
            total += len;
            at += node->share;
        } else {
            node->length = 0.0f;
            node->inverse = 0.0f;
        }
    }
    nodes[n - 1].start = at;
    nodes[n - 1].share = 0.0f;
    nodes[n - 1].length = 0.0f;
    nodes[n - 1].inverse = 0.0f;
    if (n >= 3) {
        float ax;
        float ay;
        float az;
        float bx;
        float by;
        float bz;
        float x;
        float y;
        float z;

        ax = nodes[0].pos.x;
        ay = nodes[0].pos.y;
        az = nodes[0].pos.z;
        bx = nodes[1].pos.x;
        by = nodes[1].pos.y;
        bz = nodes[1].pos.z;
        x = 0.0f;
        y = 1.0f;
        z = 0.0f;
        last = &nodes[n - 1];
        for (node = &nodes[1]; node != last; node++) {
            float cx;
            float cy;
            float cz;
            float dx;
            float dy;
            float dz;
            float len2;
            float inv;

            cx = node[1].pos.x;
            cy = node[1].pos.y;
            cz = node[1].pos.z;
            dx = cx - ax;
            dy = cy - ay;
            dz = cz - az;
            len2 = dx * dx + dy * dy + dz * dz;
            if (len2 > 9.999999e-09f) {
                inv = 1.0f / Sqrt(len2);
                x = dx * inv;
                y = dy * inv;
                z = dz * inv;
            }
            ax = bx;
            ay = by;
            az = bz;
            node->dir.x = x;
            node->dir.y = y;
            node->dir.z = z;
            bx = cx;
            by = cy;
            bz = cz;
        }
    }
    {
        float ax;
        float ay;
        float az;
        float dx;
        float dy;
        float dz;
        float len2;
        float inv;

        ax = nodes[0].pos.x;
        ay = nodes[0].pos.y;
        az = nodes[0].pos.z;
        dx = nodes[1].pos.x - ax;
        dy = nodes[1].pos.y - ay;
        dz = nodes[1].pos.z - az;
        len2 = dx * dx + dy * dy + dz * dz;
        if (len2 > 9.999999e-09f) {
            inv = 1.0f / Sqrt(len2);
            nodes[0].dir.x = dx * inv;
            nodes[0].dir.y = dy * inv;
            nodes[0].dir.z = dz * inv;
        } else if (n >= 3) {
            nodes[0].dir = nodes[1].dir;
        } else {
            Set(&nodes[0].dir, 0.0f, 1.0f, 0.0f);
        }
    }
    {
        Node *tail;
        float ax;
        float ay;
        float az;
        float dx;
        float dy;
        float dz;
        float len2;
        float inv;

        tail = &nodes[n - 1];
        ax = tail[-1].pos.x;
        ay = tail[-1].pos.y;
        az = tail[-1].pos.z;
        dx = tail->pos.x - ax;
        dy = tail->pos.y - ay;
        dz = tail->pos.z - az;
        len2 = dx * dx + dy * dy + dz * dz;
        if (len2 > 9.999999e-09f) {
            inv = 1.0f / Sqrt(len2);
            tail->dir.x = dx * inv;
            tail->dir.y = dy * inv;
            tail->dir.z = dz * inv;
        } else {
            tail->dir = tail[-1].dir;
        }
    }
    {
        Node *cur;
        Node *end;

        end = &nodes[n - 1];
        for (cur = nodes; cur != end; cur++) {
            float ax;
            float ay;
            float az;
            float dx;
            float dy;
            float dz;

            ax = cur->dir.x;
            ay = cur->dir.y;
            az = cur->dir.z;
            dx = cur[1].dir.x - ax;
            dy = cur[1].dir.y - ay;
            dz = cur[1].dir.z - az;
            Scale(&cur->bend, dx, dy, dz, cur->inverse);
        }
    }
    Set(&nodes[n - 1].bend, 0.0f, 0.0f, 0.0f);
    path->length = total;
}
