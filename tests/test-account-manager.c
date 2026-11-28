/*
 * Copyright 2024-2026 Jan-Michael Brummer
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include <camel/camel.h>

#include "stamp-account-manager.h"

static void
test_empty_manager (void)
{
  g_autoptr (StampAccountManager) manager = stamp_account_manager_new (NULL);

  g_assert_nonnull (manager);
  g_assert_cmpuint (g_list_model_get_n_items (G_LIST_MODEL (manager)), ==, 0);
  g_assert_null (g_list_model_get_item (G_LIST_MODEL (manager), 0));
  g_assert_true (g_list_model_get_item_type (G_LIST_MODEL (manager)) == STAMP_TYPE_ACCOUNT);
  g_assert_null (stamp_account_manager_find_by_mail_uid (manager, "missing"));
  g_assert_null (stamp_account_manager_get_session (manager));
}

int
main (int argc, char **argv)
{
  g_test_init (&argc, &argv, NULL);

  g_test_add_func ("/account-manager/empty", test_empty_manager);

  return g_test_run ();
}
