/* EnemyController_IdleCollision__FP21EnemyCtrlr_UpdateDataUiUiP4VEC4T3f -- 1716 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Separates two overlapping enemies along the horizontal line between them and
 * tells those that moved towards the other to move away. If neither did, the
 * one whose partner was moving has to give way, or both do.
 * The results of the near-zero tests are narrowed to a byte before they are
 * tested, and the height difference and the two moved coordinates are stored
 * before they are overwritten, as in the original code. So is the fourth
 * component of the facing direction copied, although it is never read.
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
} EnemyCtrlr_UpdateData;

extern float sqrtf(float x);
extern float fabsf(float x);
extern int Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(void *navigate, VEC4 *pos, unsigned char *moved, unsigned int flags);
extern void MOBY_Moved__FP4Moby(Moby *moby);
extern void EnemyController_MoveAway__FP21EnemyCtrlr_UpdateDataff(EnemyCtrlr_UpdateData *contact, float x, float z);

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

static __inline__ void CopyFlat(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->z = in->z;
}

void EnemyController_IdleCollision__FP21EnemyCtrlr_UpdateDataUiUiP4VEC4T3f(EnemyCtrlr_UpdateData *contacts, unsigned int first, unsigned int second, VEC4 *firstMove, VEC4 *secondMove, float overlap)
{
    Body *a = contacts[first].body;
    Body *b = contacts[second].body;
    Moby *mobyA = a->moby;
    Moby *mobyB = b->moby;
    int pending = 1;
    VEC4 delta;
    VEC4 target;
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
        Copy(&target, &mobyA->pos);
        AddFlat(&target, &delta, -overlap);
        if (Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(a->navigate, &target, 0, 4)) {
            CopyFlat(&mobyA->pos, &target);
            MOBY_Moved__FP4Moby(mobyA);
        }
    } else if (a->navigate == 0 && b->navigate != 0) {
        Copy(&target, &mobyB->pos);
        AddFlat(&target, &delta, overlap);
        if (Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(b->navigate, &target, 0, 4)) {
            CopyFlat(&mobyB->pos, &target);
            MOBY_Moved__FP4Moby(mobyB);
        }
    } else {
        Copy(&target, &mobyA->pos);
        AddFlat(&target, &delta, overlap * -0.5f);
        if (Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(a->navigate, &target, 0, 4)) {
            CopyFlat(&mobyA->pos, &target);
            MOBY_Moved__FP4Moby(mobyA);
        }
        Copy(&target, &mobyB->pos);
        AddFlat(&target, &delta, overlap * 0.5f);
        if (Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(b->navigate, &target, 0, 4)) {
            CopyFlat(&mobyB->pos, &target);
            MOBY_Moved__FP4Moby(mobyB);
        }
        if (Dot(firstMove, &delta) > 0.0f) {
            pending = 0;
            EnemyController_MoveAway__FP21EnemyCtrlr_UpdateDataff(&contacts[first], -delta.x, -delta.z);
        }
        if (Dot(secondMove, &delta) < 0.0f) {
            EnemyController_MoveAway__FP21EnemyCtrlr_UpdateDataff(&contacts[second], delta.x, delta.z);
            pending = 0;
        }
        if (pending) {
            if (!(unsigned char)IsZero(firstMove->x) && !(unsigned char)IsZero(firstMove->z)) {
                EnemyController_MoveAway__FP21EnemyCtrlr_UpdateDataff(&contacts[second], delta.x, delta.z);
            } else if (!(unsigned char)IsZero(secondMove->x) && !(unsigned char)IsZero(secondMove->z)) {
                EnemyController_MoveAway__FP21EnemyCtrlr_UpdateDataff(&contacts[first], -delta.x, -delta.z);
            } else {
                EnemyController_MoveAway__FP21EnemyCtrlr_UpdateDataff(&contacts[first], -delta.x, -delta.z);
                EnemyController_MoveAway__FP21EnemyCtrlr_UpdateDataff(&contacts[second], delta.x, delta.z);
            }
        }
    }
}
