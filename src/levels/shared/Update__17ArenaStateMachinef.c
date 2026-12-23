/* Update__17ArenaStateMachinef -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Advances the slow motion effect, then the states of the machine.
 */

typedef struct SlowMotion {
    unsigned char active;           /* 0x00 */
    char pad_01[0x13];
} SlowMotion;

typedef struct ArenaStateMachine {
    void *first;                    /* 0x00 */
    void *current;                  /* 0x04 */
    void *previous;                 /* 0x08 */
    void *owner;                    /* 0x0C */
    void *moby;                     /* 0x10 */
    SlowMotion slowMotion;          /* 0x14 */
} ArenaStateMachine;

extern void func_L03_155830(SlowMotion *slowMotion, float dt);
extern void Update__12StateMachinef(ArenaStateMachine *self, float dt);

void Update__17ArenaStateMachinef(ArenaStateMachine *self, float dt)
{
    func_L03_155830(&self->slowMotion, dt);
    Update__12StateMachinef(self, dt);
}
