#include <telepathy-glib/telepathy-glib.h>

#include "sign-in-failure.h"

static GVariant *
changed (guint status, guint reason)
{
  GVariantBuilder b;

  g_variant_builder_init (&b, G_VARIANT_TYPE_VARDICT);
  g_variant_builder_add (&b, "{sv}", "ConnectionStatus", g_variant_new_uint32 (status));
  g_variant_builder_add (&b, "{sv}", "ConnectionStatusReason", g_variant_new_uint32 (reason));
  return g_variant_ref_sink (g_variant_builder_end (&b));
}

static void
test_authentication_failure_is_a_sign_in_failure (void)
{
  GVariant *v = changed (TP_CONNECTION_STATUS_DISCONNECTED,
      TP_CONNECTION_STATUS_REASON_AUTHENTICATION_FAILED);

  g_assert_true (sign_in_failed (v));
  g_variant_unref (v);
}

static void
test_other_disconnects_are_not (void)
{
  GVariant *requested = changed (TP_CONNECTION_STATUS_DISCONNECTED,
      TP_CONNECTION_STATUS_REASON_REQUESTED);
  GVariant *network = changed (TP_CONNECTION_STATUS_DISCONNECTED,
      TP_CONNECTION_STATUS_REASON_NETWORK_ERROR);

  g_assert_false (sign_in_failed (requested));
  g_assert_false (sign_in_failed (network));
  g_variant_unref (requested);
  g_variant_unref (network);
}

static void
test_connecting_is_not (void)
{
  /* The reason stays AuthenticationFailed while the user reconnects */
  GVariant *v = changed (TP_CONNECTION_STATUS_CONNECTING,
      TP_CONNECTION_STATUS_REASON_AUTHENTICATION_FAILED);

  g_assert_false (sign_in_failed (v));
  g_variant_unref (v);
}

static void
test_changes_without_the_status_are_not (void)
{
  GVariantBuilder b;
  GVariant *v;

  g_variant_builder_init (&b, G_VARIANT_TYPE_VARDICT);
  g_variant_builder_add (&b, "{sv}", "ConnectionStatusReason",
      g_variant_new_uint32 (TP_CONNECTION_STATUS_REASON_AUTHENTICATION_FAILED));
  g_variant_builder_add (&b, "{sv}", "Nickname", g_variant_new_string ("x"));
  v = g_variant_ref_sink (g_variant_builder_end (&b));

  g_assert_false (sign_in_failed (v));
  g_variant_unref (v);
}

static void
test_ill_typed_values_are_not (void)
{
  GVariantBuilder b;
  GVariant *v;

  g_variant_builder_init (&b, G_VARIANT_TYPE_VARDICT);
  g_variant_builder_add (&b, "{sv}", "ConnectionStatus", g_variant_new_string ("2"));
  g_variant_builder_add (&b, "{sv}", "ConnectionStatusReason", g_variant_new_string ("3"));
  v = g_variant_ref_sink (g_variant_builder_end (&b));

  g_assert_false (sign_in_failed (v));
  g_variant_unref (v);
}

static void
test_account_name_is_the_path_below_the_account_tree (void)
{
  gchar *name = account_name_from_path (
      "/org/freedesktop/Telepathy/Account/haze/telegram_tdlib/telegram_20");

  g_assert_cmpstr (name, ==, "haze/telegram_tdlib/telegram_20");
  g_free (name);
}

static void
test_paths_outside_the_account_tree_have_no_name (void)
{
  g_assert_null (account_name_from_path ("/org/freedesktop/Telepathy/AccountManager"));
  g_assert_null (account_name_from_path ("/org/freedesktop/Telepathy/Account/"));
  g_assert_null (account_name_from_path (NULL));
}

int
main (int argc, char **argv)
{
  g_test_init (&argc, &argv, NULL);
  g_test_add_func ("/sign-in-failure/authentication-failure",
      test_authentication_failure_is_a_sign_in_failure);
  g_test_add_func ("/sign-in-failure/other-disconnects", test_other_disconnects_are_not);
  g_test_add_func ("/sign-in-failure/connecting", test_connecting_is_not);
  g_test_add_func ("/sign-in-failure/without-status", test_changes_without_the_status_are_not);
  g_test_add_func ("/sign-in-failure/ill-typed", test_ill_typed_values_are_not);
  g_test_add_func ("/account-name/below-the-tree",
      test_account_name_is_the_path_below_the_account_tree);
  g_test_add_func ("/account-name/outside-the-tree",
      test_paths_outside_the_account_tree_have_no_name);
  return g_test_run ();
}
