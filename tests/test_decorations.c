#include "decorations.h"

static void
test_desktop_defaults (void)
{
  g_assert_cmpint (cuali_decorations_choose (NULL, NULL, NULL), ==,
                   CUALI_DECORATIONS_CLIENT);
  g_assert_cmpint (cuali_decorations_choose ("KDE", NULL, NULL), ==,
                   CUALI_DECORATIONS_SYSTEM);
  g_assert_cmpint (cuali_decorations_choose ("XFCE:KDE", NULL, NULL), ==,
                   CUALI_DECORATIONS_SYSTEM);
  g_assert_cmpint (cuali_decorations_choose ("GNOME", NULL, NULL), ==,
                   CUALI_DECORATIONS_CLIENT);
}

static void
test_overrides (void)
{
  g_assert_cmpint (cuali_decorations_choose ("KDE", "1", NULL), ==,
                   CUALI_DECORATIONS_CLIENT);
  g_assert_cmpint (cuali_decorations_choose ("GNOME", "0", NULL), ==,
                   CUALI_DECORATIONS_SYSTEM);
  g_assert_cmpint (cuali_decorations_choose ("KDE", "1", "system"), ==,
                   CUALI_DECORATIONS_SYSTEM);
  g_assert_cmpint (cuali_decorations_choose ("GNOME", "0", "client"), ==,
                   CUALI_DECORATIONS_CLIENT);
}

int
main (int argc, char **argv)
{
  g_test_init (&argc, &argv, NULL);
  g_test_add_func ("/decorations/defaults", test_desktop_defaults);
  g_test_add_func ("/decorations/overrides", test_overrides);
  return g_test_run ();
}
