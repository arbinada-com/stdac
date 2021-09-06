include(../stdac-common.pri)

TEMPLATE = lib
TARGET = stdac
CONFIG += staticlib

INCLUDEPATH += \
    ./include \
    ./include/stdac

win32 {
    contains(QMAKE_CXX, cl) {
        # Up MSVC warning level
        QMAKE_CXXFLAGS_WARN_ON -= -W3
        QMAKE_CXXFLAGS_WARN_ON += -W4
    }
}

SOURCES += \
    src/provider_info.cpp \
    src/utils/locale_utils.cpp \
    src/utils/string_utils.cpp

HEADERS += \
    include/platforms.h \
    include/provider_info.h \
    include/stdac.h \
    include/stdac_version.h \
    src/utils/locale_utils.h \
    src/utils/string_utils.h
