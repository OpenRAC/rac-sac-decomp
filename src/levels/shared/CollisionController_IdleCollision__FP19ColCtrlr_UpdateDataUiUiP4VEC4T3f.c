/* CollisionController_IdleCollision__FP19ColCtrlr_UpdateDataUiUiP4VEC4T3f -- 1528 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Separates two overlapping mobys along the horizontal line between them and
 * tells the controllers of those that moved towards the other to move away. If
 * neither did, the one whose partner was moving has to give way, or both do.
 * The results of the near-zero tests are narrowed to a byte before they are
 * tested, and the height difference is stored before it is cleared, as in the
 * original code.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_16D9A8.c.
 */

typedef struct {
    float x, y, z, w;
} VEC4;

typedef struct {
    char pad_00[0x20];
    VEC4 front; /* 0x20 */
    VEC4 pos;   /* 0x30 */
} Moby;

typedef struct {
    Moby *moby;
    void *navigate;
} Body;

typedef struct {
    Body *body;
    char pad_04[0x1C];
} ColCtrlr_UpdateData;

extern float sqrtf(float x);
extern float fabsf(float x);
extern void Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(void *navigate, VEC4 *pos, unsigned char *moved, unsigned int flags);
extern void MOBY_Moved__FP4Moby(Moby *moby);
extern void CollisionController_MoveAway__FP19ColCtrlr_UpdateDataff(ColCtrlr_UpdateData *contact, float x, float z);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Copy(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Sub(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const VEC4 *a, const VEC4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(len < 9.5367431640625e-07f)) {
        float inv;

        len = Sqrt(len);
        inv = 1.0f / len;
        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

static __inline__ float SetFlatLength(VEC4 *v, float wanted)
{
    float square = v->x * v->x + v->z * v->z;
    float length;

    if (square < 9.5367431640625e-07f)
        return 0.0f;
    length = Sqrt(square);
    square = wanted / length;
    v->x = square * v->x;
    v->z = square * v->z;
    return length;
}

static __inline__ int IsZero(float x)
{
    return fabsf(x) <= 0.00001f;
}

static __inline__ void AddFlat(VEC4 *v, const VEC4 *delta, float amount)
{
    v->x += delta->x * amount;
    v->z += delta->z * amount;
}

static __inline__ void Push(Body *body, Moby *moby, const VEC4 *delta, float amount)
{
    AddFlat(&moby->pos, delta, amount);
    Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(body->navigate, &moby->pos, 0, 0);
    MOBY_Moved__FP4Moby(moby);
}

void CollisionController_IdleCollision__FP19ColCtrlr_UpdateDataUiUiP4VEC4T3f(ColCtrlr_UpdateData *contacts, unsigned int first, unsigned int second, VEC4 *firstMove, VEC4 *secondMove, float overlap)
{
    Body *a = contacts[first].body;
    Body *b = contacts[second].body;
    Moby *mobyA = a->moby;
    Moby *mobyB = b->moby;
    int pending = 1;
    VEC4 delta;
    float distance;

    firstMove->y = 0.0f;
    secondMove->y = 0.0f;
    Normalize(firstMove);
    Normalize(secondMove);
    Sub(&delta, &mobyB->pos, &mobyA->pos);
    delta.y = 0.0f;
    distance = SetFlatLength(&delta, 1.0f);
    overlap -= distance;
    if (distance == 0.0f)
        Copy(&delta, &mobyA->front);
    if (a->navigate != 0 && b->navigate == 0) {
        Push(a, mobyA, &delta, -overlap);
    } else if (a->navigate == 0 && b->navigate != 0) {
        Push(b, mobyB, &delta, overlap);
    } else {
        Push(a, mobyA, &delta, overlap * -0.5f);
        Push(b, mobyB, &delta, overlap * 0.5f);
        if (Dot(firstMove, &delta) > 0.0f) {
            pending = 0;
            CollisionController_MoveAway__FP19ColCtrlr_UpdateDataff(&contacts[first], -delta.x, -delta.z);
        }
        if (Dot(secondMove, &delta) < 0.0f) {
            CollisionController_MoveAway__FP19ColCtrlr_UpdateDataff(&contacts[second], delta.x, delta.z);
            pending = 0;
        }
        if (pending) {
            if (!(unsigned char)IsZero(firstMove->x) && !(unsigned char)IsZero(firstMove->z)) {
                CollisionController_MoveAway__FP19ColCtrlr_UpdateDataff(&contacts[second], delta.x, delta.z);
            } else if (!(unsigned char)IsZero(secondMove->x) && !(unsigned char)IsZero(secondMove->z)) {
                CollisionController_MoveAway__FP19ColCtrlr_UpdateDataff(&contacts[first], -delta.x, -delta.z);
            } else {
                CollisionController_MoveAway__FP19ColCtrlr_UpdateDataff(&contacts[first], -delta.x, -delta.z);
                CollisionController_MoveAway__FP19ColCtrlr_UpdateDataff(&contacts[second], delta.x, delta.z);
            }
        }
    }
}
