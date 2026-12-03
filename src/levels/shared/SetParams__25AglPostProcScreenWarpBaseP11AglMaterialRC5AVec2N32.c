/* Run the existing handlers in their original order. */

extern void SetMaterial__25AglPostProcScreenWarpBaseP11AglMaterial(int, int);
extern void SetVerts__25AglPostProcScreenWarpBaseRC5AVec2N31(int, void *, void *, void *, void *);

void SetParams__25AglPostProcScreenWarpBaseP11AglMaterialRC5AVec2N32(int argument1, int argument2, unsigned int *argument3, unsigned int *argument4, unsigned int *argument5, unsigned int *argument6)
{
    SetMaterial__25AglPostProcScreenWarpBaseP11AglMaterial(argument1,argument2);
    SetVerts__25AglPostProcScreenWarpBaseRC5AVec2N31(argument1,argument3,argument4,argument5,argument6);
}
