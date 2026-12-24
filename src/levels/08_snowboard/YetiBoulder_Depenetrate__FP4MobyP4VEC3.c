/* YetiBoulder_Depenetrate__FP4MobyP4VEC3 -- 328 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pushes a position out of every other active boulder it touches, on the ground plane.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, z; } VEC2;

typedef struct Moby Moby;

typedef struct MobyType {
    char pad_00[0x0C];
    Moby *mobys;                            /* 0x0C */
    char pad_10[0x2C];
    unsigned int count;                     /* 0x3C */
} MobyType;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x04];
    MobyType *type;                         /* 0x40 */
    char pad_44[0x20];
    unsigned int flags;                     /* 0x64 */
    char pad_68[0x18];
};

extern float sqrtf(float x);

void YetiBoulder_Depenetrate__FP4MobyP4VEC3(Moby *self, VEC3 *pos)
{
    MobyType *type = self->type;
    unsigned int i;

    for (i = 0; i < type->count; i++) {
        Moby *other = &type->mobys[i];

        if (other != self && (other->flags & 7) == 1) {
            VEC2 away;
            float square;

            away.x = pos->x - other->pos.x;
            away.z = pos->z - other->pos.z;
            square = away.x * away.x + away.z * away.z;
            if (square < 3.5f * 3.5f) {
                float distance = sqrtf(square);
                float overlap = 3.5f - distance;
                float scale;

                scale = overlap / distance;
                pos->x += away.x * scale;
                pos->z += away.z * scale;
            }
        }
    }
}
