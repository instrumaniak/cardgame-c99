// tests/test_fog.c — Unit tests for fog visibility logic
#include "logic/fog.h"

#include <criterion/criterion.h>

Test(fog, row_visible_current) {
  cr_assert_eq(rowVisible(0, 0), true);
  cr_assert_eq(rowVisible(1, 1), true);
  cr_assert_eq(rowVisible(5, 5), true);
}

Test(fog, row_visible_plus_one) {
  cr_assert_eq(rowVisible(1, 0), true);
  cr_assert_eq(rowVisible(2, 1), true);
}

Test(fog, row_visible_plus_two) {
  cr_assert_eq(rowVisible(2, 0), true);
  cr_assert_eq(rowVisible(3, 1), true);
}

Test(fog, row_visible_plus_three_not_visible) {
  cr_assert_eq(rowVisible(3, 0), false);
  cr_assert_eq(rowVisible(4, 1), false);
}

Test(fog, row_before_current_not_visible) {
  cr_assert_eq(rowVisible(0, 1), false);
  cr_assert_eq(rowVisible(0, 5), false);
}

Test(fog, no_eyes_no_fog) {
  cr_assert_eq(rowFog(0, 0, 0), false);
  cr_assert_eq(rowFog(1, 0, 0), false);
  cr_assert_eq(rowFog(2, 0, 0), false);
}

Test(fog, one_eye_fog_on_plus_two) {
  cr_assert_eq(rowFog(0, 0, 1), false);
  cr_assert_eq(rowFog(1, 0, 1), false);
  cr_assert_eq(rowFog(2, 0, 1), true);
}

Test(fog, two_eyes_fog_on_plus_one_and_plus_two) {
  cr_assert_eq(rowFog(0, 0, 2), false);
  cr_assert_eq(rowFog(1, 0, 2), true);
  cr_assert_eq(rowFog(2, 0, 2), true);
}

Test(fog, non_visible_rows_never_fogged) {
  cr_assert_eq(rowFog(3, 0, 2), false);
  cr_assert_eq(rowFog(-1, 0, 1), false);
}

Test(fog, nonzero_current_row) {
  cr_assert_eq(rowFog(3, 1, 1), true);
  cr_assert_eq(rowFog(3, 1, 2), true);
  cr_assert_eq(rowFog(2, 1, 1), false);
}