/* Dump__C5AVec3 -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs the three components of a vector, each widened from float to double,
 * with an unindented log line.
 */

typedef struct AVec3 {
    float x;
    float y;
    float z;
} AVec3;

extern char D_FE_0012FE78[];
extern void Printf_NoIndent__6ApeLogPCce(const char *fmt, ...);

void Dump__C5AVec3(const AVec3 *self)
{
    Printf_NoIndent__6ApeLogPCce(D_FE_0012FE78, self->x, self->y, self->z);
}
