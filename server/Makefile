# Linux / macOS: make        Windows (MinGW): mingw32-make
CXX      := g++
CXXFLAGS := -std=c++14 -g -Wall
TARGET   := ../pop3_server

COMMON_DIR := ../common
INCLUDES   := -I$(COMMON_DIR) -I$(COMMON_DIR)/cli -I$(COMMON_DIR)/server -I.
SRCS       := $(filter-out MailBoxManager.cpp, $(wildcard *.cpp)) \
              $(COMMON_DIR)/socket.cpp \
              $(COMMON_DIR)/tcpsocket.cpp \
              $(COMMON_DIR)/cli/cli.cpp \
              $(wildcard $(COMMON_DIR)/server/*.cpp)
HDRS       := $(wildcard *.h) \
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

MailBoxManager.o: MailBoxManager.cpp MailBoxManager.h
	$(CXX) -std=c++17 -g -Wall $(INCLUDES) -c MailBoxManager.cpp -o $@

$(TARGET)$(EXE): $(SRCS) $(HDRS) MailBoxManager.o
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(SRCS) MailBoxManager.o -o $@ $(LIBS)

clean:
	-$(RM) $(CLEAN_TARGET) MailBoxManager.o

.PHONY: all clean
