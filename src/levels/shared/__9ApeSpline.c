/* __9ApeSpline -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs an empty spline: no name, no points, not looped.
 */

typedef struct ApeSpline {
    char name[0x20];
    unsigned int loop : 1; /* 0x20 */
    unsigned int unk_20 : 15;
    unsigned int count : 16; /* 0x22 */
    void *points;            /* 0x24 */
    float length;            /* 0x28 */
    int unk_2C;
    const void *vtable; /* 0x30 */
} ApeSpline;

extern unsigned char _vt$9ApeSpline[];

ApeSpline *__9ApeSpline(ApeSpline *self)
{
    self->vtable = _vt$9ApeSpline;
    self->loop = 0;
    self->count = 0;
    self->points = 0;
    self->length = 0.0f;
    self->unk_2C = 0;
    self->name[0] = 0;
    return self;
}
