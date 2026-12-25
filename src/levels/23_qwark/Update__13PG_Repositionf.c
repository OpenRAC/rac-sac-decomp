/* Update__13PG_Repositionf -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the common go-to-point update and calls the state's own virtual method
 * once the navigation reports 0.
 */

typedef struct PG_Reposition PG_Reposition;

typedef struct {
    char pad_00[0x20];
    short delta;                        /* 0x20 */
    short index;                        /* 0x22 */
    void (*method)(void *self);         /* 0x24 */
} PG_RepositionVtable;

typedef struct {
    char pad_00[0x0C];
    int *result;                        /* 0x0C */
} StateMachine;

struct PG_Reposition {
    char pad_00[0x04];
    StateMachine *machine;              /* 0x04 */
    const PG_RepositionVtable *vtable;  /* 0x08 */
};

extern void Update__20BasicNavigateToPointf(PG_Reposition *self, float dt);

void Update__13PG_Repositionf(PG_Reposition *self, float dt)
{
    int *result = self->machine->result;

    Update__20BasicNavigateToPointf(self, dt);
    if (*result == 0) {
        self->vtable->method((char *)self + self->vtable->delta);
    }
}
