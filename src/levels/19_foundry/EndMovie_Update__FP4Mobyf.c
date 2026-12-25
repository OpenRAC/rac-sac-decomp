/* EndMovie_Update__FP4Mobyf -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Requests the end movie once, when the player enters the start trigger. The movie
 * returned by the request is not used.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct AglMovie AglMovie;

typedef struct EndMovieParams {
    const void *trigger;                    /* 0x00 */
} EndMovieParams;

typedef struct EndMovieState {
    unsigned int movie;                     /* 0x00 */
} EndMovieState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[9];
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47[0xD];
    EndMovieParams *params;                 /* 0x54 */
    EndMovieState *state;                   /* 0x58 */
} Moby;

extern Moby *g_pActivePlayer;
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const VEC3 *point);
extern void EndMovie_MovieFinished__FPv(void *data);
extern AglMovie *VID_MovieRequest__FUibPFPv_vPviT1(unsigned int id, unsigned char loop, void (*done)(void *), void *data, int priority, unsigned char skippable);

void EndMovie_Update__FP4Mobyf(Moby *self, float dt)
{
    if (self->phase != 1) {
        EndMovieState *state = self->state;

        if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(self->params->trigger, &g_pActivePlayer->pos)) {
            VID_MovieRequest__FUibPFPv_vPviT1(self->mode, 1, EndMovie_MovieFinished__FPv, self, state->movie, 1);
            self->phase = 1;
        }
    }
}
