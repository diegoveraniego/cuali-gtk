#include "decorations.h"

static CualiDecorations selected_mode = CUALI_DECORATIONS_CLIENT;

static gboolean
desktop_is_plasma (const char *desktop)
{
  if (desktop == NULL)
    return FALSE;

  g_auto (GStrv) parts = g_strsplit_set (desktop, ":;", -1);
  for (gsize i = 0; parts[i] != NULL; i++) {
    if (g_ascii_strcasecmp (parts[i], "KDE") == 0 ||
        g_ascii_strcasecmp (parts[i], "Plasma") == 0)
      return TRUE;
  }
  return FALSE;
}

CualiDecorations
cuali_decorations_choose (const char *desktop,
                          const char *gtk_csd,
                          const char *override)
{
  if (g_strcmp0 (override, "client") == 0)
    return CUALI_DECORATIONS_CLIENT;
  if (g_strcmp0 (override, "system") == 0)
    return CUALI_DECORATIONS_SYSTEM;

  /* Respect an existing GTK setting before choosing a desktop default. */
  if (g_strcmp0 (gtk_csd, "1") == 0)
    return CUALI_DECORATIONS_CLIENT;
  if (g_strcmp0 (gtk_csd, "0") == 0)
    return CUALI_DECORATIONS_SYSTEM;

  return desktop_is_plasma (desktop) ? CUALI_DECORATIONS_SYSTEM
                                     : CUALI_DECORATIONS_CLIENT;
}

void
cuali_decorations_configure (void)
{
  const char *override = g_getenv ("CUALI_DECORATIONS");
  selected_mode = cuali_decorations_choose (g_getenv ("XDG_CURRENT_DESKTOP"),
                                             g_getenv ("GTK_CSD"), override);

  /* GTK reads GTK_CSD during initialization, before the first window exists. */
  if (g_strcmp0 (override, "client") == 0)
    g_setenv ("GTK_CSD", "1", TRUE);
  else if (g_strcmp0 (override, "system") == 0)
    g_setenv ("GTK_CSD", "0", TRUE);
  else if (g_getenv ("GTK_CSD") == NULL &&
           selected_mode == CUALI_DECORATIONS_SYSTEM)
    g_setenv ("GTK_CSD", "0", FALSE);
}

gboolean
cuali_decorations_use_system (void)
{
  return selected_mode == CUALI_DECORATIONS_SYSTEM;
}
