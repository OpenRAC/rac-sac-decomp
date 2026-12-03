/* Run the existing handlers in their original order. */

extern void GU_AccelDescelFrameCorrect__FPffT0fff(float, float, float, float, void *, void *);

void GU_AccelDescelFrameCorrect__FP4VEC3T0RC4VEC3RC12SpringParams(float *argument1, float *argument2, float *argument3, float *argument4)
{
    GU_AccelDescelFrameCorrect__FPffT0fff(*argument3,*argument4,argument4[1],argument4[2],argument1,argument2);
    GU_AccelDescelFrameCorrect__FPffT0fff (argument3[1],*argument4,argument4[1],argument4[2],argument1 + 1,argument2 + 1);
    GU_AccelDescelFrameCorrect__FPffT0fff (argument3[2],*argument4,argument4[1],argument4[2],argument1 + 2,argument2 + 2);
}
