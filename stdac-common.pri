# QMake common settings for both library and test projects
#

CONFIG -= qt
CONFIG -= app_bundle
CONFIG -= lex yacc

STDAC_ARCH = $$QT_ARCH
STDAC_PLATFORM = unknown
win32: STDAC_PLATFORM = win32
win64: STDAC_PLATFORM = win32
linux: STDAC_PLATFORM = linux

STDAC_CONF =
# Set destination directories
DESTDIR_SUBDIR = $${STDAC_ARCH}/$${STDAC_PLATFORM}
CONFIG(debug, debug|release) {
    DESTDIR_SUBDIR = bin/debug/$${STDAC_ARCH}/$${STDAC_PLATFORM}
    STDAC_CONF = Debug
}
CONFIG(release, debug|release) {
    DESTDIR_SUBDIR = bin/release/$${STDAC_ARCH}/$${STDAC_PLATFORM}
    STDAC_CONF = Release
}

DESTDIR = $${DESTDIR_SUBDIR}
OBJECTS_DIR = $${DESTDIR_SUBDIR}
MOC_DIR = $${DESTDIR_SUBDIR}/moc
RCC_DIR = $${DESTDIR_SUBDIR}/rcc
UI_DIR = $${DESTDIR_SUBDIR}/ui
#message(DESTDIR ($$TARGET): $$DESTDIR)

CONFIG(stdac_gen_makefile) {
    CONFIG -= qmake_use
    CONFIG -= qtc_run
    CONFIG -= debug_and_release
    CONFIG -= debug_and_release_target
    CONFIG += no_autoqmake
    # Set specific makefile name
    win32:MAKEFILE = Makefile-$${STDAC_ARCH}-$${STDAC_PLATFORM}.$${STDAC_CONF}
    linux:MAKEFILE = Makefile-$${STDAC_ARCH}-$${STDAC_PLATFORM}.$${STDAC_CONF}
    message(MAKEFILE: $$MAKEFILE)
}

win32 {
    CONFIG += c++2a
    QMAKE_CXXFLAGS += -std:c++latest
    # -std:c++20 => cl : Command line warning D9025 : overriding '/std:c++20' with '/std:c++latest'
}
unix {
    QMAKE_CXXFLAGS += -std=c++20 -pthread
}


# Copies the given file to the destination directory after link event
defineTest(PostLink_CopyFile) {
    src_file = $$1
    dest_dir = $$2
    # Replace slashes in paths with backslashes for Windows
    win32:src_file ~= s,/,\\,g
    win32:dest_dir ~= s,/,\\,g
    QMAKE_POST_LINK += $$QMAKE_COPY $$quote($$src_file) $$quote($$dest_dir) $$escape_expand(\\n)
    export(QMAKE_POST_LINK)
}
