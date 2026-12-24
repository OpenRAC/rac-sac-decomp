/* SimpleLinePart_Spawn__FUcPC4VEC4T1fP4VEC4UiUifUcUc14DRAW_BlendMode16ParticleTexturesbT12_ -- 576 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns a line particle between two points with a colour for each end, a
 * drift, a life in frames and an optional fade for each end.
 * The retail code converts the resolution flag to 0 or 1 again before both calls.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0E3400.c.
 */

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    unsigned int color;
    Vec3 pos;
    float width;
} End;

typedef struct {
    Vec3 drift;
    short life;
    char pad0E[2];
    float fadeStep[2];
    float fade[2];
    char pad20[0xC];
    unsigned int colorA;
    char pad30[0xC];
    unsigned int colorB;
} Motion;

typedef struct Beam {
    void (*update)(struct Beam *beam);
    char pad04[4];
    End end[2];
    Motion motion;
} Beam;

extern int g_ParticleTextureHandles[];

extern Beam *PART_EMU_SpawnTexRepeatTypeCInternal__FUi14DRAW_BlendModeUs19PART_EMU_AccessMode23PART_EMU_ResolutionMode(
    unsigned int count, int blend, unsigned short texture, int access, int resolution);
extern Beam *PART_EMU_SpawnTypeCInternal__FUi14DRAW_BlendModeUs19PART_EMU_AccessMode23PART_EMU_ResolutionMode(
    unsigned int count, int blend, unsigned short texture, int access, int resolution);
extern void SimpleLinePart_Update__FP13ParticleTypeC(Beam *beam);

Beam *SimpleLinePart_Spawn__FUcPC4VEC4T1fP4VEC4UiUifUcUc14DRAW_BlendMode16ParticleTexturesbT12_(
    unsigned char count, const VEC4 *from, const VEC4 *to, float width, VEC4 *drift, unsigned int colorA,
    unsigned int colorB, float life, unsigned char fadeA, unsigned char fadeB, int blend, int texture,
    unsigned char highResolution, unsigned char repeat)
{
    Beam *beam;
    Motion *motion;
    int frames;
    float fade;

    if (repeat)
        beam = PART_EMU_SpawnTexRepeatTypeCInternal__FUi14DRAW_BlendModeUs19PART_EMU_AccessMode23PART_EMU_ResolutionMode(
            count, blend, g_ParticleTextureHandles[texture], 0, highResolution != 0);
    else
        beam = PART_EMU_SpawnTypeCInternal__FUi14DRAW_BlendModeUs19PART_EMU_AccessMode23PART_EMU_ResolutionMode(
            count, blend, g_ParticleTextureHandles[texture], 0, highResolution != 0);
    if (beam == 0)
        return 0;
    beam->update = SimpleLinePart_Update__FP13ParticleTypeC;
    beam->end[0].color = colorA;
    beam->end[1].color = colorB;
    frames = (int)life;
    motion = &beam->motion;
    beam->end[0].pos.x = from->x;
    beam->end[0].pos.y = from->y;
    beam->end[0].pos.z = from->z;
    beam->end[1].pos.x = to->x;
    beam->end[1].pos.y = to->y;
    beam->end[1].pos.z = to->z;
    beam->end[0].width = width;
    beam->end[1].width = width;
    motion->drift.x = drift->x;
    motion->drift.y = drift->y;
    motion->drift.z = drift->z;
    motion->life = frames;
    if (fadeA) {
        fade = (float)(colorA >> 24);
        motion->fade[0] = fade;
        motion->colorA = colorA & 0xFFFFFF;
        motion->fadeStep[0] = fade / (life * 0.5f);
    } else {
        motion->fadeStep[0] = 0.0f;
    }
    if (fadeB) {
        fade = (float)(colorB >> 24);
        motion->fade[1] = fade;
        motion->colorB = colorB & 0xFFFFFF;
        motion->fadeStep[1] = fade / life;
    } else {
        motion->fadeStep[1] = 0.0f;
    }
    return beam;
}
