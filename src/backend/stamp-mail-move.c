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

#include "stamp-mail-move.h"
#include "stamp-thread-tree.h"

void
stamp_move_entry_free (gpointer data)
{
  StampMoveEntry *entry = data;

  g_clear_object (&entry->source_folder);
  g_clear_object (&entry->account);
  g_clear_pointer (&entry->uids, g_ptr_array_unref);
  g_free (entry);
}

CamelFolder *
stamp_pending_move_get_target (StampPendingMove  move,
                               StampAccount     *account)
{
  switch (move) {
    case STAMP_PENDING_MOVE_ARCHIVE:
      return stamp_account_get_mail_archives_folder (account);
    case STAMP_PENDING_MOVE_JUNK:
      return stamp_account_get_mail_junk_folder (account);
    case STAMP_PENDING_MOVE_TRASH:
    default:
      return stamp_account_get_mail_trash_folder (account);
  }
}

static StampMoveEntry *
move_entry_new (CamelFolder  *folder,
                StampAccount *account)
{
  StampMoveEntry *entry = g_new0 (StampMoveEntry, 1);

  entry->source_folder = g_object_ref (folder);
  entry->account = g_object_ref (account);
  entry->uids = g_ptr_array_new_with_free_func (g_free);

  return entry;
}

StampMoveEntry *
stamp_move_entry_new_for_nodes (CamelFolder  *folder,
                                StampAccount *account,
                                GPtrArray    *nodes)
{
  StampMoveEntry *entry = move_entry_new (folder, account);

  for (guint i = 0; i < nodes->len; i++) {
    g_autoptr (GPtrArray) folder_uids = stamp_thread_tree_collect_uids_for_folder (nodes->pdata[i], folder);

    for (guint ui = 0; ui < folder_uids->len; ui++)
      g_ptr_array_add (entry->uids, g_strdup (g_ptr_array_index (folder_uids, ui)));
  }

  return entry;
}

GList *
stamp_move_entries_collect (GPtrArray *nodes,
                            GPtrArray *accounts)
{
  g_autoptr (GHashTable) by_folder = g_hash_table_new (g_direct_hash, g_direct_equal);
  GList *entries = NULL;

  for (guint i = 0; i < nodes->len; i++) {
    StampAccount *account = accounts->pdata[i];
    g_autoptr (GPtrArray) all = stamp_thread_tree_collect_nodes (nodes->pdata[i], NULL);

    if (!account)
      continue;

    for (guint m = 0; m < all->len; m++) {
      const CamelMessageInfo *info = camel_folder_thread_node_get_item (all->pdata[m]);
      g_autoptr (CamelFolderSummary) summary = NULL;
      CamelFolder *msg_folder;
      StampMoveEntry *entry;

      if (!info)
        continue;

      g_object_get (G_OBJECT (info), "summary", &summary, NULL);
      msg_folder = camel_folder_summary_get_folder (summary);
      if (!msg_folder)
        continue;

      entry = g_hash_table_lookup (by_folder, msg_folder);
      if (!entry) {
        entry = move_entry_new (msg_folder, account);
        g_hash_table_insert (by_folder, msg_folder, entry);
        entries = g_list_prepend (entries, entry);
      }

      g_ptr_array_add (entry->uids, g_strdup (camel_message_info_get_uid (info)));
    }
  }

  return entries;
}

gboolean
stamp_move_entries_prepare (GList            **entries,
                            StampPendingMove   move)
{
  gboolean has_uid = FALSE;

  for (GList *l = *entries; l;) {
    GList *next = l->next;
    const StampMoveEntry *entry = l->data;

    if (entry->source_folder == stamp_pending_move_get_target (move, entry->account)) {
      stamp_move_entry_free (l->data);
      *entries = g_list_delete_link (*entries, l);
    } else if (entry->uids->len > 0) {
      has_uid = TRUE;
    }

    l = next;
  }

  return has_uid;
}

void
stamp_move_entries_commit (GList               *entries,
                           StampPendingMove     move,
                           GCancellable        *cancellable,
                           GAsyncReadyCallback  callback,
                           gpointer             user_data)
{
  for (GList *l = entries; l; l = l->next) {
    StampMoveEntry *entry = l->data;
    CamelFolder *target = stamp_pending_move_get_target (move, entry->account);
    g_autoptr (GPtrArray) uid_array = NULL;

    if (!entry->source_folder || !target || entry->uids->len == 0)
      continue;

    uid_array = g_ptr_array_new_with_free_func (g_free);
    for (guint i = 0; i < entry->uids->len; i++)
      g_ptr_array_add (uid_array, g_strdup (g_ptr_array_index (entry->uids, i)));

    if (move == STAMP_PENDING_MOVE_TRASH) {
      for (gint idx = uid_array->len - 1; idx >= 0; idx--)
        camel_folder_set_message_flags (entry->source_folder,
                                        g_ptr_array_index (uid_array, idx),
                                        CAMEL_MESSAGE_SEEN, CAMEL_MESSAGE_SEEN);
    }

    camel_folder_transfer_messages_to (entry->source_folder, uid_array,
                                       target, TRUE,
                                       G_PRIORITY_DEFAULT, cancellable,
                                       callback, user_data);
  }
}

void
stamp_move_expunge_uids (CamelFolder *folder,
                         GPtrArray   *uids)
{
  g_autoptr (GError) error = NULL;

  for (gint idx = uids->len - 1; idx >= 0; idx--)
    camel_folder_set_message_flags (folder, uids->pdata[idx],
                                    CAMEL_MESSAGE_SEEN | CAMEL_MESSAGE_DELETED,
                                    CAMEL_MESSAGE_SEEN | CAMEL_MESSAGE_DELETED);

  camel_folder_synchronize_sync (folder, FALSE, NULL, &error);
  if (error)
    g_warning ("%s: Could not synchronize folder: %s", G_STRFUNC, error->message);
}
