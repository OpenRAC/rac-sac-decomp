/* Run the existing handlers in their original order. */

extern void Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(float, void *, void *);

void IKLEG_UpdateLegManipulators__FP11IKLEG_State(int argument1)
{
    Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3 (*(float *)(argument1 + 0x58),(float *)(argument1 + 0x104),(float *)(argument1 + 0x10));
    Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3 (-*(float *)(argument1 + 0x58),(float *)(argument1 + 0x138),(float *)(argument1 + 0x28));
    Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3 (*(float *)(argument1 + 0x84),(float *)(argument1 + 0x16c),(float *)(argument1 + 0x1c));
}
