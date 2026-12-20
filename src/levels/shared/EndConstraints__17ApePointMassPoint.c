/* EndConstraints__17ApePointMassPoint -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends a point-mass constraint pass: when the point has a positive inverse
 * mass and is not locked, the saved position is scaled by that mass and
 * copied back to the current position.
 */

typedef unsigned int AVec3 __attribute__((mode(TI), aligned(16)));

typedef struct ApeVec4 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
    float w;                    /* 0x0C */
} ApeVec4;

typedef struct ApePointMassPoint {
    char pad_00[0x20];
    AVec3 pos;                  /* 0x20 */
    AVec3 saved;                /* 0x30 */
    char pad_40[0x52 - 0x40];
    unsigned char locked;       /* 0x52 */
    char pad_53[0x60 - 0x53];
    float invMass;              /* 0x60 */
} ApePointMassPoint;

void EndConstraints__17ApePointMassPoint(ApePointMassPoint *self)
{
    float mass = self->invMass;

    if (0.0f < mass) {
        if (self->locked == 0) {
            ApeVec4 *s = (ApeVec4 *)&self->saved;
            s->x = s->x / mass;
            s->y = s->y / mass;
            s->z = s->z / mass;
            self->pos = self->saved;
        }
    }
}
