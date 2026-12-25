/* __t17ApeLoadBalanceCnt1Z17ApeAnimCompositor -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs a load balancing counter: takes the next value of the counter shared
 * by all objects of the class.
 */

typedef struct ApeLoadBalanceCnt {
    unsigned char value;            /* 0x00 */
} ApeLoadBalanceCnt;

extern unsigned char s_counter __asm__("_Q2t17ApeLoadBalanceCnt1Z17ApeAnimCompositor45__t17ApeLoadBalanceCnt1Z17ApeAnimCompositor.0$s_counter");

ApeLoadBalanceCnt *__t17ApeLoadBalanceCnt1Z17ApeAnimCompositor(ApeLoadBalanceCnt *self)
{
    self->value = s_counter++;
    return self;
}
