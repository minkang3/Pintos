#ifndef FIXED_POINT_H
#define FIXED_POINT_H
#include <stdint.h>

typedef int32_t fixed_point;

fixed_point fp_from_int(int x);

fixed_point fp_from_frac(int num, int dem);

fixed_point fp_add(fixed_point x, fixed_point y);

fixed_point fp_sub(fixed_point x, fixed_point y);

fixed_point fp_add_int(fixed_point x, int n);

fixed_point fp_sub_int(fixed_point x, int n);

fixed_point fp_mult(fixed_point x, fixed_point y);

fixed_point fp_div(fixed_point x, fixed_point y);

fixed_point fp_mult_int(fixed_point x, int n);

fixed_point fp_div_int(fixed_point x, int n);

int fp_to_int(fixed_point x);

void fp_inc(fixed_point* x);

#endif
