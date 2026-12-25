/* PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills in the description of a particle system. A priority of -1 stands for the default
 * one of the material's primitive type.
 */

typedef struct PAR_Group PAR_Group;
typedef struct PAR_UpdateAndTesselateContext PAR_UpdateAndTesselateContext;
typedef struct VEC3 VEC3;

typedef int (*PAR_UpdateFn)(void *particles, int count, const PAR_Group *group, const PAR_UpdateAndTesselateContext *context);
typedef void (*PAR_GroupFn)(PAR_Group *group);

typedef struct PAR_System {
    unsigned int material;          /* 0x00 */
    PAR_UpdateFn update;            /* 0x04 */
    short particleSize;             /* 0x08 */
    unsigned char field_0A;         /* 0x0A */
    unsigned char priority;         /* 0x0B */
    PAR_GroupFn groupCallback;      /* 0x0C */
    void (*translate)(PAR_Group *group, const VEC3 *offset);        /* 0x10 */
} PAR_System;

extern const int D_L01_0029C978[];

void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(PAR_System *system, unsigned int material, PAR_UpdateFn update, int particleSize, int field_0A, int priority, PAR_GroupFn groupCallback)
{
    if (priority == -1) {
        priority = D_L01_0029C978[(material >> 18) & 3];
    }
    system->material = material;
    system->update = update;
    system->particleSize = particleSize;
    system->field_0A = field_0A;
    system->priority = priority;
    system->groupCallback = groupCallback;
    system->translate = 0;
}
