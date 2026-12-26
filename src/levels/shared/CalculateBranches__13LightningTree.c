/* CalculateBranches__13LightningTree -- 2540 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Grows the branches of a lightning tree. All six nodes are cleared, the first
 * one becomes the root and points along the forward vector, and a stack of
 * nodes to grow is worked off. Each node takes the direction of its parent,
 * turned by two random angles about two axes across it, with a random length
 * no longer than the parent's, then queues a random number of children in the
 * configured colour, dimmed by their depth and count. At the end every used
 * node gets the sum of the positions of its ancestors. The retail code also
 * marks the entries it takes from the stacks as unused, although they are
 * always written again before they are read.
 */

extern float sqrtf(float x);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct LightningTreeConfig {
    char pad_00[0x48];
    float minAngle;                 /* 0x48 */
    float maxAngle;                 /* 0x4C */
    float minLength;                /* 0x50 */
    float maxLength;                /* 0x54 */
    unsigned int minBranches;       /* 0x58 */
    unsigned int maxBranches;       /* 0x5C */
    unsigned int minDepth;          /* 0x60 */
    unsigned int maxDepth;          /* 0x64 */
    char pad_68[0x0C];
    unsigned int color;             /* 0x74 */
} LightningTreeConfig;

typedef struct LightningNode {
    VEC3 pos;                       /* 0x00 */
    signed char parent;             /* 0x0C: -1 when unused, itself for the root */
    unsigned int color;             /* 0x10 */
} LightningNode;

typedef struct LightningTree {
    char pad_00[0x0C];
    const LightningTreeConfig *config; /* 0x0C */
    char pad_10[8];
    LightningNode nodes[6];         /* 0x18 */
} LightningTree;

extern const VEC3 G_AtVector;
extern int rand(void);
extern float cosf(float x);
extern void RotateVec3__FP4VEC3PC4VEC3T1ff(VEC3 *out, const VEC3 *v, const VEC3 *axis, float sine, float cosine);

static __inline__ float RandomFloat(void)
{
    return (float)rand() * (1.0f / 2147483648.0f);
}

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + range * RandomFloat();
}

static __inline__ int RandomBelow(int count)
{
    return count != 0 ? rand() % count : 0;
}

static __inline__ int RandomInt(int min, int max)
{
    return min + RandomBelow(max - min);
}

static __inline__ int Less(const unsigned int *a, const unsigned int *b)
{
    return *a < *b;
}

static __inline__ const unsigned int *Min(const unsigned int *a, const unsigned int *b)
{
    return Less(a, b) ? a : b;
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float GetLength(const VEC3 *v)
{
    return Sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Normalize(VEC3 *v)
{
    Scale(v, v, 1.0f / GetLength(v));
}

static __inline__ void SetLength(VEC3 *v, float newLength)
{
    Scale(v, v, newLength / GetLength(v));
}

/* Two directions across a direction. */
static __inline__ void Perpendicular(VEC3 *a, VEC3 *b, const VEC3 *v)
{
    a->x = (v->y + 0.25f) * v->z - (v->z + 0.25f) * v->y;
    a->y = (v->z + 0.25f) * v->x - (v->x + 0.25f) * v->z;
    a->z = (v->x + 0.25f) * v->y - (v->y + 0.25f) * v->x;
    Cross(b, v, a);
}

static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    *cosine = cosf(angle);
    *sine = Sqrt(1.0f - *cosine * *cosine);
    if (angle < 0.0f)
        *sine = -*sine;
}

/* Marks an entry that was taken from a stack as unused. */
#define CLEAR_ENTRY(STACK, INDEX) { (STACK)[INDEX] = 0xFFFFFFFF; }

void CalculateBranches__13LightningTree(LightningTree *self)
{
    unsigned int nodeStack[6];
    unsigned int parentStack[6];
    unsigned int depthStack[6];
    float lengths[6];
    unsigned int count = 0;
    unsigned int nodeCount;
    unsigned int depthLimit;
    unsigned int i;
    int j;
/* Scales one 8-bit channel of a packed colour. */
#define SCALE_CHANNEL(COLOR, SHIFT, FADE) \
    COLOR = (COLOR & ~(0xFF << SHIFT)) | ((int)((float)((COLOR >> SHIFT) & 0xFF) * FADE) << SHIFT)

    for (i = 0; i < 6; i++) {
        Set(&self->nodes[i].pos, 0.0f, 0.0f, 0.0f);
        self->nodes[i].parent = -1;
    }
    Copy(&self->nodes[0].pos, &G_AtVector);
    self->nodes[0].parent = 0;
    lengths[0] = self->config->maxLength;
    self->nodes[0].color = 0xFFFFFFFF;
    depthStack[count] = 0;
    depthLimit = RandomInt(self->config->minDepth, self->config->maxDepth);
    nodeStack[count] = 0;
    parentStack[count] = 0;
    count++;
    nodeCount = 1;
    while (count != 0) {
        unsigned int node, parent, depth;

        count--;
        node = nodeStack[count];
        depth = depthStack[count];
        parent = parentStack[count];
        CLEAR_ENTRY(depthStack, count);
        CLEAR_ENTRY(nodeStack, count);
        CLEAR_ENTRY(parentStack, count);
        self->nodes[node].parent = parent;
        {
            VEC3 axis1;
            VEC3 axis2;
            VEC3 dir;
            float angle, sine, cosine;

            Copy(&dir, &self->nodes[parent].pos);
            Perpendicular(&axis1, &axis2, &dir);
            Normalize(&axis1);
            Normalize(&axis2);
            angle = RandomRange(self->config->minAngle, self->config->maxAngle);
            SinCos(angle, &sine, &cosine);
            RotateVec3__FP4VEC3PC4VEC3T1ff(&self->nodes[node].pos, &self->nodes[parent].pos, &axis1, sine, cosine);
            angle = RandomRange(self->config->minAngle, self->config->maxAngle);
            SinCos(angle, &sine, &cosine);
            RotateVec3__FP4VEC3PC4VEC3T1ff(&self->nodes[node].pos, &self->nodes[node].pos, &axis2, sine, cosine);
            lengths[node] = RandomRange(self->config->minLength, lengths[parent]);
            SetLength(&self->nodes[node].pos, lengths[node]);
        }
        if (nodeCount < 6 && depth + 1 < depthLimit) {
            unsigned int branches = RandomInt(self->config->minBranches, self->config->maxBranches);
            unsigned int room = 6 - nodeCount;
            unsigned int color;
            float left, inverse, fade;
            unsigned int k;

            branches = *Min(&branches, &room);
            left = (float)depthLimit - (float)depth;
            inverse = 1.0f / (float)depthLimit;
            fade = left * inverse / (float)branches;
            color = self->config->color;
            SCALE_CHANNEL(color, 24, fade);
            SCALE_CHANNEL(color, 16, fade);
            SCALE_CHANNEL(color, 0, fade);
            SCALE_CHANNEL(color, 8, fade);
            for (k = 0; k < branches; k++) {
                nodeStack[count] = nodeCount;
                parentStack[count] = node;
                depthStack[count] = depth + 1;
                self->nodes[nodeCount].color = color;
                count++;
                nodeCount++;
            }
        }
    }
    for (j = 6 - 1; j >= 0; j--) {
        if (self->nodes[j].parent != -1) {
            VEC3 sum;
            signed char k = j;

            Set(&sum, 0.0f, 0.0f, 0.0f);
            while (self->nodes[k].parent != k) {
                k = self->nodes[k].parent;
                Add(&sum, &sum, &self->nodes[k].pos);
            }
            Copy(&self->nodes[j].pos, &sum);
        }
    }
}
