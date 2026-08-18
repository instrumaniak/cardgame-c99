// tests/test_easing.c — Unit tests for easing functions
#include "anim/easing.h"

#include <criterion/criterion.h>

Test(easing, lerp_endpoints) {
  cr_assert_float_eq(lerp(0.0f, 10.0f, 0.0f), 0.0f, 1e-4f);
  cr_assert_float_eq(lerp(0.0f, 10.0f, 1.0f), 10.0f, 1e-4f);
  cr_assert_float_eq(lerp(0.0f, 10.0f, 0.5f), 5.0f, 1e-4f);
}

Test(easing, lerp_reversed_direction) {
  cr_assert_float_eq(lerp(10.0f, 0.0f, 0.0f), 10.0f, 1e-4f);
  cr_assert_float_eq(lerp(10.0f, 0.0f, 1.0f), 0.0f, 1e-4f);
  cr_assert_float_eq(lerp(10.0f, 0.0f, 0.5f), 5.0f, 1e-4f);
}

Test(easing, lerp_negative_values) {
  cr_assert_float_eq(lerp(-5.0f, 5.0f, 0.5f), 0.0f, 1e-4f);
  cr_assert_float_eq(lerp(-10.0f, -5.0f, 0.5f), -7.5f, 1e-4f);
}

Test(easing, easeInOut_boundary) {
  cr_assert_float_eq(easeInOut(0.0f), 0.0f, 1e-4f);
  cr_assert_float_eq(easeInOut(1.0f), 1.0f, 1e-4f);
}

Test(easing, easeInOut_midpoint) {
  cr_assert_float_eq(easeInOut(0.5f), 0.5f, 1e-4f);
}

Test(easing, easeInOut_symmetry) {
  cr_assert_float_eq(easeInOut(0.25f), 1.0f - easeInOut(0.75f), 1e-4f);
  cr_assert_float_eq(easeInOut(0.1f), 1.0f - easeInOut(0.9f), 1e-4f);
}

Test(easing, easeOut_boundary) {
  cr_assert_float_eq(easeOut(0.0f), 0.0f, 1e-4f);
  cr_assert_float_eq(easeOut(1.0f), 1.0f, 1e-4f);
}

Test(easing, easeOut_midpoint) {
  cr_assert_float_eq(easeOut(0.5f), 0.75f, 1e-4f);
}

Test(easing, bounce_endpoints) {
  cr_assert_float_eq(bounce(0.0f), 0.0f, 1e-4f);
  cr_assert_float_eq(bounce(1.0f), 1.0f, 1e-4f);
}

Test(easing, bounce_midpoint_positive) {
  cr_assert(bounce(0.5f) > 0.0f);
  cr_assert(bounce(0.5f) < 1.0f);
}

Test(easing, bounce_non_monotonic) {
  float prev = bounce(0.0f);
  bool hasDirectionChange = false;
  for (int i = 1; i <= 100; i++) {
    float t = i / 100.0f;
    float curr = bounce(t);
    if (curr < prev - 0.001f) {
      hasDirectionChange = true;
      break;
    }
    prev = curr;
  }
  cr_assert(hasDirectionChange);
}