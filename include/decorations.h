#ifndef CUALI_DECORATIONS_H
#define CUALI_DECORATIONS_H

#include <glib.h>

typedef enum {
  CUALI_DECORATIONS_CLIENT,
  CUALI_DECORATIONS_SYSTEM
} CualiDecorations;

CualiDecorations cuali_decorations_choose (const char *desktop,
                                            const char *gtk_csd,
                                            const char *override);
void cuali_decorations_configure (void);
gboolean cuali_decorations_use_system (void);

#endif
