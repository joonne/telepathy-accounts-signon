#include "sign-in-failure.h"

#include <string.h>

#include <telepathy-glib/telepathy-glib.h>

gboolean
sign_in_failed (GVariant *changed)
{
  guint32 status, reason;

  return g_variant_lookup (changed, "ConnectionStatus", "u", &status) &&
      g_variant_lookup (changed, "ConnectionStatusReason", "u", &reason) &&
      status == TP_CONNECTION_STATUS_DISCONNECTED &&
      reason == TP_CONNECTION_STATUS_REASON_AUTHENTICATION_FAILED;
}

gchar *
account_name_from_path (const gchar *path)
{
  if (path == NULL ||
      !g_str_has_prefix (path, TP_ACCOUNT_OBJECT_PATH_BASE) ||
      path[strlen (TP_ACCOUNT_OBJECT_PATH_BASE)] == '\0')
    return NULL;

  return g_strdup (path + strlen (TP_ACCOUNT_OBJECT_PATH_BASE));
}
