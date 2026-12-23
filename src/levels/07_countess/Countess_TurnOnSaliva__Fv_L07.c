/* Countess_TurnOnSaliva__Fv -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows the saliva object if it is hidden and restarts its timer.
 */

typedef struct CountessVars {
    char pad_00[0xC4];
    int field_C4;                    /* 0xC4 */
} CountessVars;

typedef struct Moby {
    char pad_00[0x58];
    CountessVars *vars;              /* 0x58 */
    char pad_5C[0x18];
    unsigned short drawFlags;        /* 0x74 */
    char pad_76[3];
    unsigned char field_79;          /* 0x79 */
} Moby;

extern Moby *D_L07_0025AF5C;

extern Moby *Countess_GetInstance__Fv(void);

void Countess_TurnOnSaliva__Fv(void)
{
    if (Countess_GetInstance__Fv()->drawFlags & 8) {
        CountessVars *vars = D_L07_0025AF5C->vars;

        Countess_GetInstance__Fv()->drawFlags &= ~8;
        vars->field_C4 = 0;
        Countess_GetInstance__Fv()->field_79 = 0;
    }
}
