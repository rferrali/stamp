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

#pragma once

#include <glib.h>

G_BEGIN_DECLS

/* GTK-free search and ordering rules for the conversation list */

/*
 * Returns TRUE if every whitespace separated word of @query occurs
 * (case-insensitively) in at least one of @fields (@n_fields entries). NULL or empty fields are
 * skipped and an empty @query matches everything.
 */
gboolean
stamp_conversation_search_matches (const gchar        *query,
                                   const gchar *const *fields,
                                   gsize               n_fields);

gint
stamp_conversation_compare (gboolean important1,
                            gboolean important2,
                            guint64  timestamp1,
                            guint64  timestamp2,
                            gint64   uid1,
                            gint64   uid2,
                            gboolean important_first,
                            gboolean oldest_first);

G_END_DECLS
