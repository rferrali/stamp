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

G_BEGIN_DECLS

#define STAMP_TYPE_FOLDER_WATCHER (stamp_folder_watcher_get_type ())
G_DECLARE_FINAL_TYPE (StampFolderWatcher, stamp_folder_watcher, STAMP, FOLDER_WATCHER, GObject);

StampFolderWatcher *
stamp_folder_watcher_new (CamelFolder *folder);

CamelFolder *
stamp_folder_watcher_get_folder (StampFolderWatcher *self);

G_END_DECLS
