/* Zzz_CreateGroup__FPC7MATRIX4PC10Zzz_ConfigUi -- 296 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Spawns a chain of sleep letters whose start times are spread evenly over
 * the life of one letter, and returns the last one, or 0 on failure.
 */

typedef struct Moby Moby;
typedef struct MATRIX4 MATRIX4;

typedef struct Zzz_Config {
    char pad_00[0xC];
    float duration;     /* 0x0C */
    float fadeInRate;   /* 0x10 */
    float fadeOutRate;  /* 0x14 */
} Zzz_Config;

typedef struct Zzz_State {
    char pad_00[0x14];
    Moby *next;         /* 0x14 */
} Zzz_State;

struct Moby {
    char pad_00[0x58];
    Zzz_State *state;   /* 0x58 */
};

extern Moby *Zzz_Spawn__FPC7MATRIX4PC10Zzz_Configf(const MATRIX4 *mtx, const Zzz_Config *config, float delay);

Moby *Zzz_CreateGroup__FPC7MATRIX4PC10Zzz_ConfigUi(const MATRIX4 *mtx, const Zzz_Config *config, unsigned int count)
{
    Moby *moby = 0;
    Moby *previous = 0;
    float delay = 0.0f;
    float life = config->duration + 1.0f / (config->fadeInRate * 25.0f) + 1.0f / (config->fadeOutRate * 25.0f);
    float step = life / count;
    unsigned int i;

    for (i = 0; i < count; i++) {
        moby = Zzz_Spawn__FPC7MATRIX4PC10Zzz_Configf(mtx, config, delay);
        if (moby == 0) {
            return 0;
        }
        moby->state->next = previous;
        previous = moby;
        delay += step;
    }
    return moby;
}
