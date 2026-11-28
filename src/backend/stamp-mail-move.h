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

#include <camel/camel.h>

#include "stamp-account.h"

G_BEGIN_DECLS

typedef enum {
  STAMP_PENDING_MOVE_TRASH,
  STAMP_PENDING_MOVE_ARCHIVE,
  STAMP_PENDING_MOVE_JUNK,
} StampPendingMove;

/* Messages of one source folder that are about to be moved */
typedef struct {
  CamelFolder *source_folder;
  StampAccount *account;
  GPtrArray *uids;
} StampMoveEntry;

void
stamp_move_entry_free (gpointer data);

/* Folder the messages of @account end up in for @move */
CamelFolder *
stamp_pending_move_get_target (StampPendingMove  move,
                               StampAccount     *account);

/* One entry for @folder holding the UIDs of all @nodes that live in it */
StampMoveEntry *
stamp_move_entry_new_for_nodes (CamelFolder  *folder,
                                StampAccount *account,
                                GPtrArray    *nodes);

/*
 * Groups all messages below @nodes by their real source folder. @accounts is
 * parallel to @nodes; nodes without an account are skipped.
 */
GList *
stamp_move_entries_collect (GPtrArray *nodes,
                            GPtrArray *accounts);

/* Drops entries already in the target folder; TRUE if UIDs remain */
gboolean
stamp_move_entries_prepare (GList            **entries,
                            StampPendingMove   move);

void
stamp_move_entries_commit (GList            *entries,
                           StampPendingMove  move,
                           GCancellable     *cancellable,
                           GAsyncReadyCallback callback,
                           gpointer          user_data);

/* Permanently deletes @uids from @folder */
void
stamp_move_expunge_uids (CamelFolder *folder,
                         GPtrArray   *uids);

G_END_DECLS
