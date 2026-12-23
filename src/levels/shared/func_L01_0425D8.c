/* func_L01_0425D8 -- 940 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pushes a point back onto the boundary of a triangle in the xz plane: for the first
 * edge the point lies outside of, it is moved to the nearest point on that edge.
 */
typedef struct Vec2 {
    float x, y;
} Vec2;

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Plane {
    float nx, nz, d;
} Plane;

typedef struct Tri {
    unsigned short idx[3];
    char pad_06[2];
    Plane edge[3]; /* 0x08 */
} Tri;

typedef struct Mesh {
    char pad_00[4];
    Vec3 *verts; /* 0x04 */
} Mesh;

extern float sqrtf(float x);

static __inline__ float Vec2Normalize(Vec2 *out, const Vec2 *v)
{
    float one = 1.0f;
    float scale = v->x * v->x + v->y * v->y;
    float length;

    if (scale < 9.5367431640625e-7f)
        return 0.0f;
    length = sqrtf(scale);
    scale = one / length;
    out->x = scale * v->x;
    out->y = scale * v->y;
    return length;
}

static __inline__ Vec3 *Vertex(Mesh *mesh, int i)
{
    return &mesh->verts[i];
}

static __inline__ void ClampToEdge(Vec3 *p, Vec3 *a, Vec3 *b, Plane *pl, float dist)
{
    Vec2 dir;
    Vec2 rel;
    float len;
    float t;

    dir.x = b->x - a->x;
    dir.y = b->z - a->z;
    len = Vec2Normalize(&dir, &dir);
    rel.x = p->x - a->x;
    rel.y = p->z - a->z;
    t = dir.x * rel.x + dir.y * rel.y;
    if (t <= 0.0f) {
        p->x = a->x;
        p->z = a->z;
    } else if (len <= t) {
        p->x = b->x;
        p->z = b->z;
    } else {
        p->x = p->x + pl->nx * -dist;
        p->z = p->z + pl->nz * -dist;
    }
}

void func_L01_0425D8(Vec3 *p, Mesh *mesh, Tri *tri)
{
    Plane *pl;
    float dist;

    pl = &tri->edge[0];
    dist = p->x * pl->nx + p->z * pl->nz + pl->d;
    if (0.0f < dist) {
        ClampToEdge(p, Vertex(mesh, tri->idx[0]), Vertex(mesh, tri->idx[1]), pl, dist);
    } else {
        pl = &tri->edge[1];
        dist = p->x * pl->nx + p->z * pl->nz + pl->d;
        if (0.0f < dist) {
            ClampToEdge(p, Vertex(mesh, tri->idx[1]), Vertex(mesh, tri->idx[2]), pl, dist);
        } else {
            pl = &tri->edge[2];
            dist = p->x * pl->nx + p->z * pl->nz + pl->d;
            if (0.0f < dist) {
                ClampToEdge(p, Vertex(mesh, tri->idx[2]), Vertex(mesh, tri->idx[0]), pl, dist);
            }
        }
    }
}
