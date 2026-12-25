/* Enter__17GCSHIP_DeathState -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enters the death state of the ship: sets a flag of the ship, restarts the timer
 * and the explosion counters, counts the death and plays its sound.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct GCSSOUND_Handle GCSSOUND_Handle;

typedef struct GCSHIP_DeathState {
    const void *vtable;             /* 0x00 */
    float time;                     /* 0x04 */
    float emitCount;                /* 0x08 */
    float soundCount;               /* 0x0C */
} GCSHIP_DeathState;

extern unsigned char D_L24_003A5C28;
extern VEC3 D_L24_003A2EC8;

extern void GLOBALVARS_CountPlayerDeath__Fv(void);
extern void GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(int source, const VEC3 *pos, GCSSOUND_Handle *sound, unsigned char loop, unsigned char force);

void Enter__17GCSHIP_DeathState(GCSHIP_DeathState *self)
{
    D_L24_003A5C28 = 1;
    self->time = 0.0f;
    self->emitCount = 0.0f;
    self->soundCount = 0.0f;
    GLOBALVARS_CountPlayerDeath__Fv();
    GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(2, &D_L24_003A2EC8, 0, 0, 0);
}
