#ifndef SIGN_IN_FAILURE_H
#define SIGN_IN_FAILURE_H

#include <glib.h>

/* Whether an AccountPropertyChanged payload (a{sv}) says the account was
 * disconnected because authentication failed, which Mission Control does
 * not retry: the user has to sign in again. */
gboolean sign_in_failed (GVariant *changed);

/* The Telepathy account name ("cm/protocol/account") of an account object
 * path, or NULL for a path outside the account tree. */
gchar *account_name_from_path (const gchar *path);

#endif
