/* Show__9PunchCardPC4VEC3 -- 344 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * With the punch card cheat on and no card showing, puts a random card at the
 * position for six or seven frames, with a random size and tilt.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct PunchCard {
    char pad_00[8];
    unsigned int materials[3];              /* 0x08 */
    VEC3 pos;                               /* 0x14 */
    int timer;                              /* 0x20 */
    float scale;                            /* 0x24 */
    float angle;                            /* 0x28 */
    int index;                              /* 0x2C */
} PunchCard;

extern float D_L01_0026CEF4;
extern int CHEAT_IsActive__FUi(unsigned int cheat);
extern int rand(void);

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ int RandomBelow(int limit)
{
    return rand() % limit;
}

static __inline__ float RandomFloat(float low, float range)
{
    return low + range * ((float)rand() * (1.0f / 2147483648.0f));
}

void Show__9PunchCardPC4VEC3(PunchCard *self, const VEC3 *pos)
{
    if (CHEAT_IsActive__FUi(11) && self->timer <= 0) {
        CopyVector(&self->pos, pos);
        self->timer = RandomBelow(2) + 6;
        self->scale = RandomFloat(0.25f, 0.15f) * D_L01_0026CEF4;
        self->angle = RandomFloat(-0.34906587f, 0.69813174f);
        self->index = RandomBelow(3);
    }
}
