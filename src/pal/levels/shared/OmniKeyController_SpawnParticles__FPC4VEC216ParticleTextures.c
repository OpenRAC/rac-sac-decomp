/* OmniKeyController_SpawnParticles__FPC4VEC216ParticleTextures -- 632 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Adds up to ten particles that fly off in random directions around a point, in the
 * colour of the tile texture that burst.
 */

typedef struct VEC2 { float x, y; } VEC2;

typedef struct Particle {
    VEC2 pos;                   /* 0x00 */
    VEC2 speed;                 /* 0x08 */
    float size;                 /* 0x10 */
    float shrink;               /* 0x14 */
    unsigned int color;         /* 0x18 */
} Particle;

extern int D_L04_0028AAC0;                  /* number of live particles */
extern Particle D_L04_003D3390[128];        /* the particles */
extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);

static __inline__ float RandomFloat(void)
{
    return rand() * 4.65661287e-10f;
}

static __inline__ float RandomBelow(float limit)
{
    return RandomFloat() * limit;
}

static __inline__ float RandomRange(float from, float to)
{
    return RandomFloat() * (to - from) + from;
}

static __inline__ const int *Min(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static __inline__ int GetSpawnCount(int wanted, int space)
{
    return *Min(&wanted, &space);
}

void OmniKeyController_SpawnParticles__FPC4VEC216ParticleTextures(const VEC2 *pos, int texture)
{
    unsigned int color;
    int end;

    switch (texture) {
    case 183:
        color = 0xFF00FF00;
        break;
    case 185:
        color = 0xFFFF00A0;
        break;
    case 184:
        color = 0xFF007FFF;
        break;
    case 186:
        color = 0xFF00FFFF;
        break;
    default:
        color = 0;
        break;
    }
    end = D_L04_0028AAC0 + GetSpawnCount(10, 128 - D_L04_0028AAC0);
    for (; D_L04_0028AAC0 < end; D_L04_0028AAC0++) {
        Particle *p = &D_L04_003D3390[D_L04_0028AAC0];
        float angle = RandomFloat() * 2.0f * 3.14159265f;
        VEC2 dir;
        float distance;
        float speed;

        dir.x = cosf(angle);
        dir.y = sinf(angle);
        distance = RandomBelow(7.0f);
        p->pos.x = pos->x + dir.x * distance;
        p->pos.y = pos->y + dir.y * distance;
        speed = RandomRange(60.0f * (1.0f / 25.0f), 120.0f * (1.0f / 25.0f));
        p->speed.x = speed * dir.x;
        p->speed.y = speed * dir.y;
        p->size = 1.0f;
        p->shrink = 1.0f / RandomRange(5.0f, 10.0f);
        p->color = color;
    }
}
