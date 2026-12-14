CXX       := clang++
STD       ?= -std=c++20
OPT       ?= -O0
CXXFLAGS  := $(STD) $(OPT) -pipe
LDFLAGS   := -fuse-ld=lld -Wl,--threads=$(shell nproc)

TARGET    := main
BUILD_DIR := .build
PCH_SRC   := cpptui.hpp
PCH       := $(BUILD_DIR)/$(PCH_SRC).pch

SRCS      := $(wildcard *.cpp)
OBJS      := $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(SRCS))
DEPS      := $(OBJS:.o=.d)

# Otomatis pakai semua core CPU untuk kompilasi paralel jika ada banyak file .cpp
MAKEFLAGS += -j$(shell nproc)

.PHONY: all run clean distclean rebuild

all: $(TARGET)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Bangun precompiled header (diulang jika cpptui.hpp atau Makefile berubah)
$(PCH): $(PCH_SRC) Makefile | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -x c++-header -fpch-instantiate-templates $< -o $@

# Kompilasi tiap .cpp menjadi .o menggunakan PCH + tracking dependency header (-MMD -MP)
$(BUILD_DIR)/%.o: %.cpp $(PCH) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -MMD -MP -include-pch $(PCH) -c $< -o $@

# Link menggunakan lld multi-thread
$(TARGET): $(OBJS)
	$(CXX) $(OBJS) $(LDFLAGS) -o $@

-include $(DEPS)

run: $(TARGET)
	./$(TARGET)

# Hapus binary & object file, tetapi pertahankan PCH agar build berikutnya tetap cepat
clean:
	rm -f $(OBJS) $(DEPS) $(TARGET)

# Hapus semua hasil build termasuk PCH
distclean: clean
	rm -rf $(BUILD_DIR)

rebuild:
	$(MAKE) distclean
	$(MAKE) all
