#include <adwaita.h>
#include <gtk/gtk.h>

#include "stamp-account-manager.h"

#pragma once

G_BEGIN_DECLS

#define STAMP_TYPE_CONTACT_VIEW (stamp_contact_view_get_type ())

G_DECLARE_FINAL_TYPE (StampContactView, stamp_contact_view, STAMP, CONTACT_VIEW, AdwBreakpointBin);

GtkWidget *
stamp_contact_view_new (void);

void
stamp_contact_view_set_account_manager (StampContactView    *self,
                                        StampAccountManager *manager);

void
stamp_contact_view_show_contact (StampContactView *self,
                                 const gchar       *mail);

G_END_DECLS

