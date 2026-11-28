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

#include "stamp-conversation-query.h"

static void
test_search_empty_query (void)
{
  const gchar *fields[] = { "Alice" };

  g_assert_true (stamp_conversation_search_matches (NULL, fields, 1));
  g_assert_true (stamp_conversation_search_matches ("", fields, 1));
  g_assert_true (stamp_conversation_search_matches ("   ", fields, 1));
}

static void
test_search_words (void)
{
  const gchar *fields[] = { "Alice Example", NULL, "", "Quarterly REPORT" };

  g_assert_true (stamp_conversation_search_matches ("alice report", fields, G_N_ELEMENTS (fields)));
  g_assert_true (stamp_conversation_search_matches ("QUARTERLY", fields, G_N_ELEMENTS (fields)));
  g_assert_false (stamp_conversation_search_matches ("alice missing", fields, G_N_ELEMENTS (fields)));
  g_assert_false (stamp_conversation_search_matches ("x", NULL, 0));
}

static void
test_search_unicode (void)
{
  const gchar *fields[] = { "Grüße aus Köln" };

  g_assert_true (stamp_conversation_search_matches ("grüße", fields, G_N_ELEMENTS (fields)));
  g_assert_true (stamp_conversation_search_matches ("köln", fields, G_N_ELEMENTS (fields)));
  g_assert_true (stamp_conversation_search_matches ("KÖLN", fields, G_N_ELEMENTS (fields)));
}

static void
test_compare_time (void)
{
  g_assert_cmpint (stamp_conversation_compare (FALSE, FALSE, 10, 20, 1, 2, FALSE, FALSE), >, 0);
  g_assert_cmpint (stamp_conversation_compare (FALSE, FALSE, 20, 10, 1, 2, FALSE, FALSE), <, 0);
  g_assert_cmpint (stamp_conversation_compare (FALSE, FALSE, 10, 20, 1, 2, FALSE, TRUE), <, 0);
}

static void
test_compare_important_and_ties (void)
{
  g_assert_cmpint (stamp_conversation_compare (TRUE, FALSE, 1, 99, 1, 2, TRUE, FALSE), <, 0);
  g_assert_cmpint (stamp_conversation_compare (FALSE, TRUE, 99, 1, 1, 2, TRUE, FALSE), >, 0);
  /* Without important-first the flag is ignored */
  g_assert_cmpint (stamp_conversation_compare (TRUE, FALSE, 1, 99, 1, 2, FALSE, FALSE), >, 0);
  /* Same timestamp: larger UID first */
  g_assert_cmpint (stamp_conversation_compare (FALSE, FALSE, 5, 5, 7, 3, FALSE, FALSE), <, 0);
  /* Large timestamps must not wrap */
  g_assert_cmpint (stamp_conversation_compare (FALSE, FALSE, G_MAXUINT32, 0, 1, 2, FALSE, FALSE), <, 0);
}

int
main (int argc, char **argv)
{
  g_test_init (&argc, &argv, NULL);

  g_test_add_func ("/conversation-query/search/empty", test_search_empty_query);
  g_test_add_func ("/conversation-query/search/words", test_search_words);
  g_test_add_func ("/conversation-query/search/unicode", test_search_unicode);
  g_test_add_func ("/conversation-query/compare/time", test_compare_time);
  g_test_add_func ("/conversation-query/compare/important", test_compare_important_and_ties);

  return g_test_run ();
}
