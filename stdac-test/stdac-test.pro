include(gtest-dependency.pri)
include(../stdac-common.pri)

TEMPLATE = app
CONFIG += console
CONFIG += thread

INCLUDEPATH += \
    ../stdac/src \
    ../stdac/include

LIBS_DIR = ../stdac/$${DESTDIR_SUBDIR}
win32: LIBS += -L$$LIBS_DIR/ -lstdac
unix: LIBS += -L$$LIBS_DIR/ -lstdac
DEPENDPATH += $$LIBS_DIR
win32: PRE_TARGETDEPS += $$LIBS_DIR/stdac.lib
unix: PRE_TARGETDEPS += $$LIBS_DIR/libstdac.a
#message(Uses libs: $$LIBS)
#message(Pre targetdeps: $$PRE_TARGETDEPS)

SOURCES += \
    src/stdac_test.cpp

HEADERS += \
    src/stdac_test.h

#PostLink_CopyFile(./data/*.*, ./$$DESTDIR/)
