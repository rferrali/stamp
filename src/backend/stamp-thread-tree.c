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

#include "stamp-thread-tree.h"

gboolean
stamp_thread_tree_contains_uid (CamelFolderThreadNode *node,
                                const gchar           *uid)
{
  CamelMessageInfo *info;

  if (!node || !uid)
    return FALSE;

  info = camel_folder_thread_node_get_item (node);
  if (info && g_strcmp0 (camel_message_info_get_uid (info), uid) == 0)
    return TRUE;

  for (CamelFolderThreadNode *child = camel_folder_thread_node_get_child (node); child; child = camel_folder_thread_node_get_next (child)) {
    if (stamp_thread_tree_contains_uid (child, uid))
      return TRUE;
  }

  return FALSE;
}

gboolean
stamp_thread_tree_contains_folder_uid (CamelFolderThreadNode *node,
                                       CamelFolder           *folder,
                                       const gchar           *uid)
{
  CamelMessageInfo *info;

  if (!node || !uid)
    return FALSE;

  info = camel_folder_thread_node_get_item (node);
  if (info && g_strcmp0 (camel_message_info_get_uid (info), uid) == 0) {
    g_autoptr (CamelFolderSummary) summary = camel_message_info_ref_summary (info);

    if (summary && camel_folder_summary_get_folder (summary) == folder)
      return TRUE;
  }

  for (CamelFolderThreadNode *child = camel_folder_thread_node_get_child (node); child; child = camel_folder_thread_node_get_next (child)) {
    if (stamp_thread_tree_contains_folder_uid (child, folder, uid))
      return TRUE;
  }

  return FALSE;
}

const gchar *
stamp_thread_tree_first_uid (CamelFolderThreadNode *node)
{
  CamelMessageInfo *info;

  for (; node; node = camel_folder_thread_node_get_next (node)) {
    const gchar *uid;

    info = camel_folder_thread_node_get_item (node);
    if (info)
      return camel_message_info_get_uid (info);

    uid = stamp_thread_tree_first_uid (camel_folder_thread_node_get_child (node));
    if (uid)
      return uid;
  }

  return NULL;
}

gboolean
stamp_thread_tree_has_message_from_folder (CamelFolderThreadNode *node,
                                           CamelFolder           *folder)
{
  const CamelMessageInfo *info;

  if (!node)
    return FALSE;

  info = camel_folder_thread_node_get_item (node);
  if (info) {
    g_autoptr (CamelFolderSummary) summary = NULL;
    CamelFolder *msg_folder;

    g_object_get (G_OBJECT (info), "summary", &summary, NULL);

    msg_folder = camel_folder_summary_get_folder (summary);
    if (msg_folder == folder)
      return TRUE;
  }

  for (CamelFolderThreadNode *child = camel_folder_thread_node_get_child (node); child; child = camel_folder_thread_node_get_next (child)) {
    if (stamp_thread_tree_has_message_from_folder (child, folder))
      return TRUE;
  }

  return FALSE;
}

GPtrArray *
stamp_thread_tree_collect_nodes (CamelFolderThreadNode *node,
                                 GPtrArray             *array)
{
  CamelFolderThreadNode *child = camel_folder_thread_node_get_child (node);

  if (!array) {
    array = g_ptr_array_new ();
  }

  g_ptr_array_add (array, node);

  while (child) {
    array = stamp_thread_tree_collect_nodes (child, array);
    child = camel_folder_thread_node_get_next (child);
  }

  return array;
}

GPtrArray *
stamp_thread_tree_collect_uids_for_folder (CamelFolderThreadNode *node,
                                           CamelFolder           *folder)
{
  GPtrArray *uids = g_ptr_array_new_with_free_func (g_free);
  g_autoptr (GPtrArray) all = stamp_thread_tree_collect_nodes (node, NULL);

  for (guint i = 0; i < all->len; i++) {
    CamelFolderThreadNode *child_node = all->pdata[i];
    const CamelMessageInfo *info = camel_folder_thread_node_get_item (child_node);
    g_autoptr (CamelFolderSummary) summary = NULL;
    CamelFolder *msg_folder;

    g_object_get (G_OBJECT (info), "summary", &summary, NULL);
    msg_folder = camel_folder_summary_get_folder (summary);

    if (msg_folder == folder)
      g_ptr_array_add (uids, g_strdup (camel_message_info_get_uid (info)));
  }

  return uids;
}
