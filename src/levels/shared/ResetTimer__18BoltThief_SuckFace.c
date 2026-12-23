/* ResetTimer__18BoltThief_SuckFace -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Restarts the timer of the state with a random length of 10 to 20 seconds.
 */

typedef struct BoltThief_SuckFace {
    char pad_00[0x10];
    float timer;                    /* 0x10 */
    float duration;                 /* 0x14 */
} BoltThief_SuckFace;

extern int rand(void);

static __inline__ float RandomRange(float min, float max)
{
    return (float)rand() * 4.656612873077393e-10f * (max - min) + min;
}

void ResetTimer__18BoltThief_SuckFace(BoltThief_SuckFace *self)
{
    self->timer = 0.0f;
    self->duration = RandomRange(10.0f, 20.0f);
}
