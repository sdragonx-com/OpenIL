
# include and library directory
INCLUDEPATH += "$$PWD/include"
LIBS += -L$$PWD/lib
LIBS += -L$$PWD/lib/$${PLATFORM}

SOURCES +=   \
    $$PWD/src/format/bmp.cpp \
    $$PWD/src/il.cpp \
    $$PWD/src/il_buffer.cpp \
    $$PWD/src/il_image.cpp \
    $$PWD/src/il_io.cpp \
    $$PWD/src/il_main.cpp \
    $$PWD/src/il_memory.cpp \
    $$PWD/src/il_state.cpp

HEADERS +=   \
    $$PWD/include/UniIL/il.h \
    $$PWD/src/il_buffer.h \
    $$PWD/src/il_config.h \
    $$PWD/src/il_core.h \
    $$PWD/src/il_format.h \
    $$PWD/src/il_image.h \
    $$PWD/src/il_io.h \
    $$PWD/src/il_memory.h
