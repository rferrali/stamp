/*
 * Copyright 2025-2026 Jan-Michael Brummer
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

#include <adwaita.h>
#include <gtk/gtk.h>
#include <libebook/libebook.h>

#include "stamp-account-manager.h"
#include "stamp-account.h"
#include "stamp-contact-item.h"

G_BEGIN_DECLS

#define STAMP_TYPE_CONTACT_DETAILS (stamp_contact_details_get_type ())
G_DECLARE_FINAL_TYPE (StampContactDetails, stamp_contact_details, STAMP, CONTACT_DETAILS, GtkBox);

void
stamp_contact_details_set_account_manager (StampContactDetails *self,
                                           StampAccountManager *manager);

void
stamp_contact_details_show (StampContactDetails *self,
                            StampAccount        *account,
                            EClient             *client,
                            StampContactItem    *contact);

G_END_DECLS

