/* NAVMESH_GetTarget__FP8NavigateP4VEC2PC4VEC4 -- 904 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the point a navigating actor has to head for to reach a goal: walks the
 * mesh from the goal's triangle back to the actor's and bends the straight line
 * around each edge it misses. Returns whether the way is straight.
 * The middle of an edge is also stored in a local that is not read again, as in
 * the original.
 */

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MeshTriangle {
    char pad_00[0x30];
} MeshTriangle;

typedef struct NavMesh {
    void *header;               /* 0x00 */
    void *vertices;             /* 0x04 */
    MeshTriangle *triangles;    /* 0x08 */
    void *neighbours;           /* 0x0C */
    unsigned char *cells;       /* 0x10 */
} NavMesh;

typedef struct NavMeshUserData {
    unsigned char mesh;         /* 0x00 */
    unsigned char triangle;     /* 0x01 */
    unsigned char target;       /* 0x02 */
} NavMeshUserData;

typedef struct Navigate {
    VEC2 pos;                   /* 0x00 */
    char pad_08[0x24];
    NavMeshUserData *user;      /* 0x2C */
} Navigate;

extern NavMesh *D_L01_0031C588;
extern float sqrtf(float x);
extern int func_L01_042598(NavMesh *mesh, int from, int to);
extern unsigned char func_L01_042988(NavMesh *mesh, int triangle, int edge);
extern void func_L01_0414B0(VEC2 *start, VEC2 *end, VEC2 *direction, const NavMesh *mesh,
                            const MeshTriangle *triangle, int edge);
extern void COL_RayIntersection__FPfT0RC4VEC2N32(float *t0, float *t1, const VEC2 *origin0, const VEC2 *dir0,
                                                 const VEC2 *origin1, const VEC2 *dir1);

static __inline__ void Copy(VEC2 *out, const VEC2 *in)
{
    out->x = in->x;
    out->y = in->y;
}

static __inline__ void Subtract(VEC2 *out, const VEC2 *a, const VEC2 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
}

/* The way on the ground from a point to the goal. */
static __inline__ void SetWay(VEC2 *out, const VEC4 *goal, const VEC2 *from)
{
    out->x = goal->x - from->x;
    out->y = goal->z - from->y;
}

static __inline__ void Middle(VEC2 *out, const VEC2 *a, const VEC2 *b)
{
    out->x = (a->x + b->x) * 0.5f;
    out->y = (a->y + b->y) * 0.5f;
}

static __inline__ float Cross(const VEC2 *a, const VEC2 *b)
{
    return a->y * b->x - a->x * b->y;
}

typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool IsNearZero(float value)
{
    Bool result;

    result.value = __builtin_fabsf(value) <= 9.99999975e-06f;
    return result;
}

/* Gives a vector a new length and returns the old one. */
static __inline__ float SetLength(VEC2 *v, float length)
{
    float square = v->x * v->x + v->y * v->y;
    float old;

    if (square < 9.5367431640625e-07f) {
        return 0.0f;
    }
    old = sqrtf(square);
    square = length / old;
    v->x = square * v->x;
    v->y = square * v->y;
    return old;
}

int NAVMESH_GetTarget__FP8NavigateP4VEC2PC4VEC4(Navigate *nav, VEC2 *out, const VEC4 *goal)
{
    NavMeshUserData *user = nav->user;
    NavMesh *mesh = &D_L01_0031C588[user->mesh];
    MeshTriangle *triangle;
    VEC2 way;
    int index;
    int straight = 1;

    Copy(out, &nav->pos);
    SetWay(&way, goal, out);
    if (way.x == 0.0f && way.y == 0.0f) {
        return 1;
    }
    index = user->target;
    triangle = &mesh->triangles[index];
    while (index != user->triangle) {
        VEC2 start;
        VEC2 end;
        VEC2 direction;
        VEC2 side;
        int edge;
        int next;

        edge = func_L01_042598(mesh, index, user->triangle);
        next = func_L01_042988(mesh, index, edge);
        func_L01_0414B0(&start, &end, &direction, mesh, triangle, edge);
        Subtract(&side, &end, &start);
        if (IsNearZero(Cross(&direction, &way)).value) {
            VEC2 middle;

            straight = 0;
            Middle(&middle, &end, &start);
            Copy(out, &middle);
            SetWay(&way, goal, out);
        } else {
            float t;
            float u;
            float length = SetLength(&side, 1.0f);

            COL_RayIntersection__FPfT0RC4VEC2N32(&t, &u, &start, &side, out, &way);
            if ((t > length && u >= -9.99999975e-06f) || (t < 0.0f && u < 9.99999975e-06f)) {
                straight = 0;
                Copy(out, &end);
                SetWay(&way, goal, out);
            } else if ((t < 0.0f && u >= -9.99999975e-06f) || (t > length && u < 9.99999975e-06f)) {
                straight = 0;
                Copy(out, &start);
                SetWay(&way, goal, out);
            }
        }
        index = next;
        triangle = &mesh->triangles[index];
    }
    return straight;
}
