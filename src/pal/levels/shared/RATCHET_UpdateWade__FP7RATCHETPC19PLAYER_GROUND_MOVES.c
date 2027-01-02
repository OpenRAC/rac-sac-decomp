/* RATCHET_UpdateWade__FP7RATCHETPC19PLAYER_GROUND_MOVES -- 276 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Compares the two cue frames of an animation, divided by 30, with the time
 * window of the current step and stores one flag for each cue that falls
 * inside it. It then emits a particle burst at the actor's horizontal
 * position and stored ground height, at angles between 60 and 85 degrees from
 * the up axis.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_0412D0.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x10];
    float rate;
} Playback;

typedef struct {
    char pad_00[0x48];
    Playback *playback;
} Animated;

typedef struct {
    char pad_00[0xC];
    float first;
    float second;
} Cue;

typedef struct {
    char pad_000[0x30];
    float x;
    char pad_034[4];
    float z;
    char pad_03C[0x260 - 0x3C];
    Animated *animated;
    char pad_264[0xB84 - 0x264];
    float ground;
    unsigned char at_first;
    unsigned char at_second;
} Actor;

extern int D_L03_00295F80;
extern char D_L03_002D7F18[];
extern float MOBY_GetMobyAnimTime__FPC4Moby(Animated *o);
extern void SparkSpriteNew_CircleSpawn__FiPC4VEC3PC16SpriteEmitParamsff(int emitter, const Vec3 *center, const void *settings, float angle_min, float angle_max);

static __inline__ int Within(float time, float from, float to)
{
    return from <= time && time < to;
}

void RATCHET_UpdateWade__FP7RATCHETPC19PLAYER_GROUND_MOVES(Actor *actor, Cue *cue)
{
    Vec3 position;

    if (cue != 0) {
        float now = MOBY_GetMobyAnimTime__FPC4Moby(actor->animated);
        float next = now + actor->animated->playback->rate * (1.0f / 25.0f);

        actor->at_first = Within(cue->first / 30.0f, now, next);
        actor->at_second = Within(cue->second / 30.0f, now, next);
    }
    position.x = actor->x;
    position.z = actor->z;
    position.y = actor->ground;
    SparkSpriteNew_CircleSpawn__FiPC4VEC3PC16SpriteEmitParamsff(D_L03_00295F80, &position, D_L03_002D7F18, 1.0471976f, 1.4835298f);
}
