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

gboolean
stamp_conversation_search_matches (const gchar         *query,
                                   const gchar * const *fields,
                                   gsize                n_fields)
{
  g_autofree gchar *folded = NULL;
  g_auto (GStrv) words = NULL;

  if (!query || !*query)
    return TRUE;

  folded = g_utf8_strdown (query, -1);
  words = g_strsplit (folded, " ", -1);

  for (guint i = 0; words[i]; i++) {
    gboolean found = FALSE;

    if (!*words[i])
      continue;

    for (guint f = 0; fields && f < n_fields && !found; f++) {
      g_autofree gchar *field = NULL;

      if (!fields[f] || !*fields[f])
        continue;

      field = g_utf8_strdown (fields[f], -1);
      found = g_strstr_len (field, -1, words[i]) != NULL;
    }

    if (!found)
      return FALSE;
  }

  return TRUE;
}

gint
stamp_conversation_compare (gboolean important1,
                            gboolean important2,
                            guint64  timestamp1,
                            guint64  timestamp2,
                            gint64   uid1,
                            gint64   uid2,
                            gboolean important_first,
                            gboolean oldest_first)
{
  if (important_first && important1 != important2)
    return important1 ? -1 : 1;

  if (timestamp1 != timestamp2) {
    gint order = timestamp1 < timestamp2 ? -1 : 1;

    return oldest_first ? order : -order;
  }

  return uid1 > uid2 ? -1 : 1;
}
