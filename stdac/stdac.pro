include(../stdac-common.pri)

TEMPLATE = lib
TARGET = stdac
CONFIG += staticlib

win32 {
    contains(QMAKE_CXX, cl) {
        # Up MSVC warning level
        QMAKE_CXXFLAGS_WARN_ON -= -W3
        QMAKE_CXXFLAGS_WARN_ON += -W4
    }
}

SOURCES += \
    src/stdac.cpp

HEADERS += \
    src/stdac.h
