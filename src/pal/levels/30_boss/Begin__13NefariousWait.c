/* Begin__13NefariousWait -- 32 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts the wait between two attacks: clears its counters and sets its length.
 */

/* What the wait keeps between two frames. */
typedef struct WaitMemory {
    int elapsed;                            /* 0x00 */
    int limit;                              /* 0x04 */
    int pauseTime;                          /* 0x08 */
    unsigned char paused;                   /* 0x0C */
} WaitMemory;

typedef struct StateMachine {
    char pad_00[0xC];
    WaitMemory *memory;                     /* 0x0C */
} StateMachine;

typedef struct NefariousWait {
    int f0;                                 /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} NefariousWait;

void Begin__13NefariousWait(NefariousWait *self)
{
    WaitMemory *memory = self->machine->memory;

    memory->elapsed = 0;
    memory->pauseTime = 0;
    memory->limit = 25;
    memory->paused = 0;
}
