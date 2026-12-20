/* GetRndPointInside__C8ApeAABoxR5AVec3 -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks a random point inside an axis-aligned box, one random float per
 * axis between the box minimum and maximum, and stores it as a 16-byte
 * vector.
 */

typedef unsigned int AVec3 __attribute__((mode(TI)));

struct ApeRandom;

struct ApeAABox {
    float min[3];              /* 0x00 */
    unsigned char pad_0c[4];   /* 0x0C */
    float max[3];              /* 0x10 */
};

struct AVec3Q {
    float x;                   /* 0x00 */
    float y;                   /* 0x04 */
    float z;                   /* 0x08 */
    unsigned char pad_0c[4];   /* 0x0C */
};

extern int g_apeRandom;
extern float GetFloat32__9ApeRandomff(struct ApeRandom *self, float lo, float hi);

void GetRndPointInside__C8ApeAABoxR5AVec3(const struct ApeAABox *self, AVec3 *out)
{
    struct AVec3Q point;
    float x;
    float y;
    float z;

    x = GetFloat32__9ApeRandomff((struct ApeRandom *)&g_apeRandom, self->min[0], self->max[0]);
    y = GetFloat32__9ApeRandomff((struct ApeRandom *)&g_apeRandom, self->min[1], self->max[1]);
    z = GetFloat32__9ApeRandomff((struct ApeRandom *)&g_apeRandom, self->min[2], self->max[2]);
    point.x = x;
    point.y = y;
    point.z = z;
    *out = *(AVec3 *)&point;
}
