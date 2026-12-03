/* Run the existing handlers in their original order. */

extern void ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(int, unsigned int);

void IKLEG_AddManipulators__FP11IKLEG_StateP10ANIM_Mixer(int argument1, int argument2)
{
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(argument2,argument1 + 0xf0);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(argument2,argument1 + 0x124);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(argument2,argument1 + 0x158);
}
