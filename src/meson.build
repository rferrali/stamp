types_headers = [
  'views/contact/contact-list/stamp-contact-list.h'
]

enums = gnome.mkenums_simple('stamp-type-builtins',
  sources: types_headers
)

stamp_sources = [
  'main.c',
  'stamp-application.c',
  'stamp-credentials-prompter.c',
  'stamp-preferences.c',
  'stamp-preferences-account.c',
  'stamp-preferences-out-of-office.c',
  'stamp-preferences-signatures.c',
  'stamp-paned.c',
  'stamp-input-helpers.c',
  'stamp-time-helpers.c',
  'stamp-ui-helpers.c',
  'stamp-webview.c',
  'stamp-window.c',
  'views/stamp-avatar-loader.c',
  'views/stamp-header-bar.c',
  'views/stamp-item.c',
  'views/stamp-tag.c',
  'views/stamp-rich-text-editor.c',
  'views/stamp-date-time-picker.c',
  'views/contact/stamp-contact-details.c',
  'views/contact/stamp-contact-view.c',
  'views/contact/contact-list/stamp-contact-item.c',
  'views/contact/contact-list/stamp-contact-list.c',
  'views/contact/contact-list/stamp-contact-row.c',
  'views/contact/book-list/stamp-book-account-item.c',
  'views/contact/book-list/stamp-book-item.c',
  'views/contact/book-list/stamp-book-list.c',
  'views/contact/book-list/stamp-book-row.c',
  'views/mail/stamp-mail-view.c',
  'views/mail/conversation-list/stamp-conversation-item.c',
  'views/mail/conversation-list/stamp-conversation-list.c',
  'views/mail/conversation-list/stamp-conversation-list-store.c',
  'views/mail/conversation-list/stamp-conversation-row.c',
  'views/mail/composer/stamp-composer.c',
  'views/mail/composer/stamp-composer-from.c',
  'views/mail/composer/stamp-contact-completion.c',
  'views/mail/folder-list/stamp-account-item.c',
  'views/mail/folder-list/stamp-collection-item.c',
  'views/mail/folder-list/stamp-folder-item.c',
  'views/mail/folder-list/stamp-folder-list.c',
  'views/mail/folder-list/stamp-folder-row.c',
  'views/mail/message-list/stamp-attachment-button.c',
  'views/mail/message-list/stamp-message-list.c',
  'views/mail/message-list/stamp-message-list-item.c',
  'views/mail/message-list/stamp-meeting-details.c',
  'views/mail/message-list/stamp-message-header.c',
  enums,
]

blueprint_input = files(
  'shortcuts-dialog.blp',
  'stamp-preferences.blp',
  'stamp-preferences-account.blp',
  'stamp-preferences-out-of-office.blp',
  'stamp-preferences-account-editor.blp',
  'stamp-preferences-signatures.blp',
  'stamp-preferences-signatures-editor.blp',
  'stamp-window.blp',
  'views/stamp-header-bar.blp',
  'views/stamp-tag.blp',
  'views/stamp-rich-text-editor.blp',
  'views/stamp-date-time-picker.blp',
  'views/contact/stamp-contact-details.blp',
  'views/contact/stamp-contact-view.blp',
  'views/contact/contact-list/stamp-contact-list.blp',
  'views/contact/contact-list/stamp-contact-row.blp',
  'views/contact/book-list/stamp-book-list.blp',
  'views/contact/book-list/stamp-book-row.blp',
  'views/mail/stamp-mail-view.blp',
  'views/mail/conversation-list/stamp-conversation-list.blp',
  'views/mail/conversation-list/stamp-conversation-row.blp',
  'views/mail/composer/stamp-composer.blp',
  'views/mail/composer/stamp-contact-completion.blp',
  'views/mail/folder-list/stamp-folder-list.blp',
  'views/mail/folder-list/stamp-folder-row.blp',
  'views/mail/message-list/stamp-attachment-button.blp',
  'views/mail/message-list/stamp-message-header.blp',
  'views/mail/message-list/stamp-message-list.blp',
  'views/mail/message-list/stamp-message-list-item.blp',
  'views/mail/message-list/stamp-meeting-details.blp',
)

if get_option('calendar')
  blueprint_input += files('views/calendar/stamp-calendar-view.blp')
endif

blueprints = custom_target('blueprints',
  input: blueprint_input,
  output: '.',
  command: [find_program('blueprint-compiler'), 'batch-compile', '@OUTPUT@', '@CURRENT_SOURCE_DIR@', '@INPUT@'],
)

backend_sources = files(
  'backend/stamp-account.c',
  'backend/stamp-account-manager.c',
  'backend/stamp-folder-watcher.c',
  'backend/stamp-thread-tree.c',
  'backend/stamp-conversation-query.c',
  'backend/stamp-mail-move.c',
  'backend/stamp-bimi.c',
  'backend/stamp-category.c',
  'backend/stamp-crypto-keys.c',
  'backend/stamp-helper.c',
  'backend/stamp-m365-calendar.c',
  'backend/stamp-meeting-response.c',
  'backend/stamp-mime-parser.c',
  'backend/stamp-out-of-office.c',
  'backend/stamp-photo-cache.c',
  'backend/stamp-scheduler.c',
  'backend/stamp-session.c',
  'backend/stamp-settings.c',
  'backend/stamp-signature.c',
  'backend/stamp-signature-store.c',
)

backend_deps = [
  dependency('gio-unix-2.0'),
  dependency('camel-1.2', version: '>= 3.28'),
  dependency('evolution-ews'),
  dependency('evolution-microsoft365'),
  dependency('libsoup-3.0'),
  dependency('libedataserver-1.2'),
  dependency('libebook-1.2'),
  dependency('libedata-book-1.2'),
  dependency('libebook-contacts-1.2'),
  dependency('libpsl'),
  dependency('nss'),
  dependency('gpgme'),
  dependency('gdk-pixbuf-2.0'),
  cc.find_library('resolv'),
  cc.find_library('m'),
]

libstamp_backend = static_library('stamp-backend',
  backend_sources,
  dependencies: [backend_deps, config_h],
  include_directories: include_directories('.', 'backend'),
)

stamp_backend_dep = declare_dependency(
  link_with: libstamp_backend,
  dependencies: backend_deps,
  include_directories: include_directories('backend'),
)

stamp_deps = [
  dependency('gtk4'),
  dependency('gio-unix-2.0'),
  dependency('libadwaita-1', version: '>= 1.4'),
  dependency('gsettings-desktop-schemas'),
  dependency('gstreamer-1.0'),
  dependency('libedataserverui4-1.0'),
  dependency('libportal-gtk4', version: '>= 0.6'),
  dependency('webkitgtk-6.0'),
]

if get_option('calendar')
  stamp_deps += dependency('gcal-1', fallback: ['gnome-calendar', 'libgcal_dep'])
  stamp_sources += [
    'views/calendar/stamp-calendar-view.c',
    'views/calendar/stamp-calendar-list.c',
  ]
endif

stamp_resources = gnome.compile_resources('stamp-resources',
  'stamp.gresource.xml',
  c_name: 'stamp',
  dependencies: [blueprints, appstream_file],
)

stamp_sources += stamp_resources

stamp_includes = include_directories(
  '.',
  'backend',
  'views',
  'views/calendar',
  'views/contact',
  'views/contact/book-list',
  'views/contact/contact-list',
  'views/mail',
  'views/mail/composer',
  'views/mail/folder-list',
  'views/mail/conversation-list',
  'views/mail/message-list',
)

if get_option('calendar')
  stamp_sources += gnome.compile_resources('stamp-calendar-resources',
    'stamp-calendar.gresource.xml',
    c_name: 'stamp_calendar',
    dependencies: [blueprints],
  )
endif

executable('stamp', stamp_sources,
  dependencies: [stamp_deps, stamp_backend_dep, config_h],
  include_directories: stamp_includes,
       install: true,
)

subdir('web-process-extension')
