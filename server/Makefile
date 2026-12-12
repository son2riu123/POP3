# Linux / macOS: make        Windows (MinGW): mingw32-make
CXX      := g++
CXXFLAGS := -std=c++14 -g -Wall
TARGET   := ../pop3_server

COMMON_DIR := ../common
INCLUDES   := -I$(COMMON_DIR) -I$(COMMON_DIR)/cli -I$(COMMON_DIR)/server -I.
SRCS       := $(wildcard *.cpp) \
              $(COMMON_DIR)/socket.cpp \
              $(COMMON_DIR)/tcpsocket.cpp \
              $(COMMON_DIR)/cli/cli.cpp \
              $(wildcard $(COMMON_DIR)/server/*.cpp)
HDRS       := $(wildcard *.h) \
              $(COMMON_DIR)/protocol.h \
              $(COMMON_DIR)/socket.h \
              $(COMMON_DIR)/tcpsocket.h \
              $(COMMON_DIR)/cli/cli.h \
              $(wildcard $(COMMON_DIR)/server/*.h)

ifeq ($(OS),Windows_NT)
  LIBS         := -lws2_32
  EXE          := .exe
  RM           := del /Q
  CLEAN_TARGET := $(subst /,\,$(TARGET)$(EXE))
else
  ifeq ($(shell uname -s),Linux)
    LIBS := -pthread
  endif
  RM           := rm -rf
  CLEAN_TARGET := $(TARGET)$(EXE) $(TARGET).dSYM
endif

all: $(TARGET)$(EXE)

$(TARGET)$(EXE): $(SRCS) $(HDRS)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(SRCS) -o $@ $(LIBS)

clean:
	-$(RM) $(CLEAN_TARGET)

.PHONY: all clean
