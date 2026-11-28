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

#include "stamp-folder-watcher.h"

struct _StampFolderWatcher {
  GObject parent_instance;

  CamelFolder *folder;
  gulong changed_id;
};

G_DEFINE_FINAL_TYPE (StampFolderWatcher, stamp_folder_watcher, G_TYPE_OBJECT);

enum {
  CONVERSATIONS_CHANGED,
  LAST_SIGNAL,
};

static guint signals[LAST_SIGNAL] = { 0 };

static GPtrArray *
non_empty (GPtrArray *array)
{
  return array && array->len > 0 ? array : NULL;
}

static void
on_folder_changed (CamelFolder           *folder,
                   CamelFolderChangeInfo *changes,
                   gpointer               user_data)
{
  StampFolderWatcher *self = STAMP_FOLDER_WATCHER (user_data);
  GPtrArray *added = non_empty (changes->uid_added);
  GPtrArray *removed = non_empty (changes->uid_removed);
  GPtrArray *changed = non_empty (changes->uid_changed);

  if (!added && !removed && !changed)
    return;

  g_signal_emit (self, signals[CONVERSATIONS_CHANGED], 0, added, removed, changed);
}

static void
stamp_folder_watcher_dispose (GObject *object)
{
  StampFolderWatcher *self = STAMP_FOLDER_WATCHER (object);

  if (self->folder)
    g_clear_signal_handler (&self->changed_id, self->folder);
  g_clear_object (&self->folder);

  G_OBJECT_CLASS (stamp_folder_watcher_parent_class)->dispose (object);
}

static void
stamp_folder_watcher_class_init (StampFolderWatcherClass *klass)
{
  G_OBJECT_CLASS (klass)->dispose = stamp_folder_watcher_dispose;

  signals[CONVERSATIONS_CHANGED] = g_signal_new ("conversations-changed", G_OBJECT_CLASS_TYPE (klass),
                                                 G_SIGNAL_RUN_LAST,
                                                 0, NULL, NULL, NULL,
                                                 G_TYPE_NONE,
                                                 3,
                                                 G_TYPE_PTR_ARRAY,
                                                 G_TYPE_PTR_ARRAY,
                                                 G_TYPE_PTR_ARRAY);
}

static void
stamp_folder_watcher_init (StampFolderWatcher *self)
{
}

StampFolderWatcher *
stamp_folder_watcher_new (CamelFolder *folder)
{
  StampFolderWatcher *self;

  g_return_val_if_fail (CAMEL_IS_FOLDER (folder), NULL);

  self = g_object_new (STAMP_TYPE_FOLDER_WATCHER, NULL);
  self->folder = g_object_ref (folder);
  self->changed_id = g_signal_connect_object (folder, "changed", G_CALLBACK (on_folder_changed), self, G_CONNECT_DEFAULT);

  return self;
}

CamelFolder *
stamp_folder_watcher_get_folder (StampFolderWatcher *self)
{
  g_return_val_if_fail (STAMP_IS_FOLDER_WATCHER (self), NULL);

  return self->folder;
}
