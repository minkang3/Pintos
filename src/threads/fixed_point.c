#include "fixed_point.h"
#include <stdio.h>
#include <stdint.h>

#define p 17
#define q 14
#define f (1 << 14)

typedef int32_t fixed_point;

fixed_point fp_from_int(int x) {
  if (x > 131072 || x < -131072) {
    return 0; // TODO: Change to assert
  }
  fixed_point ret = x * f;
  return ret;
}

fixed_point fp_from_frac(int num, int dem) {
  fixed_point fp_num = fp_from_int(num);
  fixed_point fp_dem = fp_from_int(dem);

  return ((int64_t)fp_num * f) / fp_dem;
}

fixed_point fp_add(fixed_point x, fixed_point y) {
  return x + y;
}

fixed_point fp_sub(fixed_point x, fixed_point y) {
  return x - y;
}

fixed_point fp_add_int(fixed_point x, int n) {
  return x + fp_from_int(n);
}

fixed_point fp_sub_int(fixed_point x, int n) {
  return x - fp_from_int(n);
}

fixed_point fp_mult(fixed_point x, fixed_point y) {
  return ((int64_t)x) * y / f;
}

fixed_point fp_div(fixed_point x, fixed_point y) {
  return ((int64_t)x) * f / y;
}

fixed_point fp_mult_int(fixed_point x, int n) {
  return x * n;
}

fixed_point fp_div_int(fixed_point x, int n) {
  return x / n;
}

int fp_to_int(fixed_point x) {
  return (x + (x >= 0 ? f/2 : (-f/2))) / f;
}

void fp_inc(fixed_point* x) {
  *x += f;
}
