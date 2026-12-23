/* Lvl08Satellite_Shake__FP4Moby -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Displaces the satellite horizontally by a random distance in a random
 * direction and marks it as shaken.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float x;
    float y;
} VEC2;

typedef struct {
    float min;
    float max;
} Range;

typedef struct {
    char pad_00[0xC];
    unsigned char shaken;     /* 0x0C */
} SatelliteState;

typedef struct {
    char pad_00[0x30];
    VEC3 pos;                 /* 0x30 */
    char pad_3C[0x58 - 0x3C];
    SatelliteState *state;    /* 0x58 */
} Moby;

extern Range D_L23_00243B60;
extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);

static __inline__ float Random(void)
{
    return rand() * 4.65661287e-10f;
}

static __inline__ float RandomRange(Range *range)
{
    float min = range->min;
    float span = range->max - min;

    return min + span * Random();
}

static __inline__ void Offset(VEC3 *pos, VEC2 *dir, float distance)
{
    pos->x += dir->x * distance;
    pos->z += dir->y * distance;
}

void Lvl08Satellite_Shake__FP4Moby(Moby *self)
{
    SatelliteState *state = self->state;
    VEC2 dir;
    float angle = Random() * 2.0f * 3.14159274f;

    dir.x = cosf(angle);
    dir.y = sinf(angle);
    Offset(&self->pos, &dir, RandomRange(&D_L23_00243B60));
    state->shaken = 1;
}
