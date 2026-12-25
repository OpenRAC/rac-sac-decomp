/* Update__8Teleport -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the parts of the teleport effect, the flash only during a part of its
 * life, then advances its phase and the scrolling texture offset.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
} Moby;

typedef struct Teleport {
    char pad_00[0x10];
    float phase;                            /* 0x10 */
    float emitted;                          /* 0x14 */
    float phaseRate;                        /* 0x18 */
    int framesLeft;                         /* 0x1C */
    Moby *moby;                             /* 0x20 */
} Teleport;

extern void UpdateFlash__8Teleport(Teleport *self);
extern void UpdateGlow__8Teleport(Teleport *self);
extern void UpdateDetail__8Teleport(Teleport *self);
extern void UpdateParticles__8Teleport(Teleport *self);
typedef struct TextureOffset { float u; } TextureOffset;
extern TextureOffset uOffset;

void Update__8Teleport(Teleport *self)
{
    if (self->framesLeft >= 3 && self->framesLeft <= 10) {
        UpdateFlash__8Teleport(self);
    }
    UpdateGlow__8Teleport(self);
    UpdateDetail__8Teleport(self);
    UpdateParticles__8Teleport(self);
    self->phase += self->phaseRate;
    uOffset.u += 0.1f;
    if (uOffset.u < 0.0f) {
        uOffset.u += 1.0f;
    } else if (uOffset.u > 1.0f) {
        uOffset.u -= 1.0f;
    }
}
