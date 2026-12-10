TEMPLATE = app
TARGET = tst_sign_in_failure

CONFIG += link_pkgconfig use_c_linker
CONFIG -= qt app_bundle
PKGCONFIG += glib-2.0 telepathy-glib

INCLUDEPATH += ../mcp-account-manager-uoa
SOURCES = tst_sign_in_failure.c \
        ../mcp-account-manager-uoa/sign-in-failure.c

# Run by the RPM build's %check; not installed.
