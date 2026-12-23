/* ResetTimer__20BoltThief_LookAround -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Restarts the state's timer and picks a random duration between 3 and 8
 * seconds.
 */

extern int rand(void);

typedef struct State {
    char pad_00[0x10];
    float timer;        /* 0x10 */
    float duration;     /* 0x14 */
} State;

static __inline__ float RandFloat(float range)
{
    return rand() * (1.0f / 2147483648.0f) * range;
}

static __inline__ float RandRange(float min, float max)
{
    return RandFloat(max - min) + min;
}

void ResetTimer__20BoltThief_LookAround(State *self)
{
    self->timer = 0.0f;
    self->duration = RandRange(3.0f, 8.0f);
}
