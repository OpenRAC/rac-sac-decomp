/* Arena4_SinginInTheRain__FP4Moby -- 620 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets the player slide: part of the player's motion builds up in a slowly
 * fading slide that is added to the position. Some player states stop the slide.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

struct Moby;

typedef struct PLAYER {
    char pad_000[0x168];
    float speed;                    /* 0x168 */
    char pad_16C[0x14];
    VEC3 motion;                    /* 0x180 */
    char pad_18C[0x13C];
    VEC3 push;                      /* 0x2C8 */
    char pad_2D4[0x7E0];
    short action;                   /* 0xAB4 */
} PLAYER;

extern PLAYER *g_pRatchetPlayer;
extern PLAYER *g_pActivePlayer;
extern VEC3 g_zeroVec3;
extern VEC3 D_L21_0028D1B0;                 /* the slide */

extern float sqrtf(float x);
extern int RATCHET_IsBoltcranking__Fv(void);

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

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float s)
{
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ unsigned char StopsSlide(const PLAYER *player)
{
    int stops = 0;

    if (player->action == 4 || player->action == 27 || player->action == 47 || player->action == 57)
        stops = 1;
    return stops;
}

int Arena4_SinginInTheRain__FP4Moby(struct Moby *self)
{
    PLAYER *player;
    VEC3 step;
    float length;
    float total;

    if (RATCHET_IsBoltcranking__Fv() || StopsSlide(g_pRatchetPlayer)) {
        Copy(&D_L21_0028D1B0, &g_zeroVec3);
        return 0;
    }
    player = g_pActivePlayer;
    AddScaled(&D_L21_0028D1B0, &D_L21_0028D1B0, &player->motion, 0.1f);
    D_L21_0028D1B0.y = 0.0f;
    length = Length(&D_L21_0028D1B0);
    if (length > 5.0f) {
        Scale(&D_L21_0028D1B0, &D_L21_0028D1B0, 1.0f / length);
        Scale(&D_L21_0028D1B0, &D_L21_0028D1B0, 5.0f);
    }
    Scale(&D_L21_0028D1B0, &D_L21_0028D1B0, 0.99f);
    Copy(&step, &D_L21_0028D1B0);
    total = length + player->speed;
    if (total > 0.2f) {
        float inverse = 1.0f / total;

        Scale(&step, &step, inverse);
        Scale(&step, &step, 0.2f);
    }
    Add(&player->push, &player->push, &step);
    return 0;
}
