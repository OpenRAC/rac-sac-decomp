/* __kernel_cosf -- 344 bytes. FE.REL 0x0CFE20 (31 placements).
 *
 * Not a match on an accepted profile. Closest: divpad:-O2 -G0.
 * First difference: body byte 0x4; 18 of 86 words differ.
 * With the span5 assembler of OpenRAC/rac5-sm-decomp
 * (tools/compiler/build_gnu_ee.sh span5) behind the gnu-ee-20261015
 * preprocessor and compiler, a route this project has not qualified, it
 * links exactly at all 31 placements.
 *
 * Cosine kernel for a reduced argument (float version of fdlibm kf_cos).
 *
 * Adapted from rac5-sm-decomp src/boot/__kernel_cosf.c.
 *
 * Reopen when that route is qualified for these bodies (a measured cause
 * and a regression control over the proved bodies), or with a source form
 * that links exactly on an accepted profile.
 */
typedef int __int32_t;
typedef unsigned int __uint32_t;

typedef union
{
  float value;
  __uint32_t word;
} ieee_float_shape_type;

#define GET_FLOAT_WORD(i,d)					\
do {								\
  ieee_float_shape_type gf_u;					\
  gf_u.value = (d);						\
  (i) = gf_u.word;						\
} while (0)

#define SET_FLOAT_WORD(d,i)					\
do {								\
  ieee_float_shape_type sf_u;					\
  sf_u.word = (i);						\
  (d) = sf_u.value;						\
} while (0)

#define one  1.0000000000e+00f
#define C1   4.1666667908e-02f
#define C2  -1.3888889225e-03f
#define C3   2.4801587642e-05f
#define C4  -2.7557314297e-07f
#define C5   2.0875723372e-09f
#define C6  -1.1359647598e-11f

float __kernel_cosf(float x, float y)
{
	float a,hz,z,r,qx;
	__int32_t ix;
	GET_FLOAT_WORD(ix,x);
	ix &= 0x7fffffff;
	if(ix<0x32000000) {
	    if(((int)x)==0) return one;
	}
	z  = x*x;
	r  = z*(C1+z*(C2+z*(C3+z*(C4+z*(C5+z*C6)))));
	if(ix < 0x3e99999a)
	    return one - ((float)0.5*z - (z*r - x*y));
	else {
	    if(ix > 0x3f480000) {
		qx = (float)0.28125;
	    } else {
	        SET_FLOAT_WORD(qx,ix-0x01000000);
	    }
	    hz = (float)0.5*z-qx;
	    a  = one-qx;
	    return a - (hz - (z*r-x*y));
	}
}
