.DEFAULT_GOAL := all
# Standalone build using devkitPro's official 3DS toolchain rules.
TARGET := angel_engine_3ds
ifeq ($(strip $(DEVKITARM)),)
$(error DEVKITARM is not set; install devkitPro 3ds-dev and source its environment)
endif
include $(DEVKITARM)/3ds_rules
PORTLIB := $(DEVKITPRO)/portlibs/3ds
ARCH := -march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft
CXXFLAGS := $(ARCH) -std=gnu++20 -O2 -Wall -Wextra -mword-relocations -ffunction-sections -fdata-sections -fno-rtti -fno-exceptions -D__3DS__ -Iinclude -I$(CTRULIB)/include -I$(PORTLIB)/include
LDFLAGS := $(ARCH) -specs=3dsx.specs -Wl,--gc-sections -Wl,-Map,$(TARGET).map -L$(CTRULIB)/lib -L$(PORTLIB)/lib
LIBS := -lcitro2d -lcitro3d -lvorbisidec -logg -lctru -lm
.PHONY: all clean cia
all: $(TARGET).3dsx
build/main.o: source/main.cpp include/core.hpp include/audio.hpp
	mkdir -p build
	$(CXX) $(CXXFLAGS) -c $< -o $@
$(TARGET).elf: build/main.o
	$(CXX) $(LDFLAGS) $^ $(LIBS) -o $@
$(TARGET).3dsx: $(TARGET).elf
	3dsxtool $< $@
# Requires approved CIA metadata; no assumed title ID or system mode.
cia: $(TARGET).elf
	test -f "$(RSF)" && test -f "$(ICON)" && test -f "$(BANNER)"
	makerom -f cia -target t -elf $< -rsf "$(RSF)" -icon "$(ICON)" -banner "$(BANNER)" -o $(TARGET).cia
clean:
	rm -rf build angel_engine_campaign.elf angel_engine_campaign.3dsx angel_engine_3d_probe.elf angel_engine_3d_probe.3dsx $(TARGET).elf $(TARGET).3dsx $(TARGET).cia $(TARGET).map

# Independent 3D GPU probe, not the finished game. Generated shader data uses explicit alignment.
.PHONY: probe
probe: angel_engine_3d_probe.3dsx
build/probe.shbin: probe/probe.v.pica
	mkdir -p build
	picasso -o $@ $<
build/probe_shbin.h: build/probe.shbin tools/embed_shader.py
	python3 tools/embed_shader.py $< $@
build/probe.o: probe/main.cpp include/probe.hpp build/probe_shbin.h
	$(CXX) $(CXXFLAGS) -Ibuild -c $< -o $@
angel_engine_3d_probe.elf: build/probe.o
	$(CXX) $(ARCH) -specs=3dsx.specs -Wl,--gc-sections -L$(CTRULIB)/lib $^ -lcitro3d -lctru -lm -o $@
angel_engine_3d_probe.3dsx: angel_engine_3d_probe.elf
	3dsxtool $< $@

# Playable diagnostic campaign: independent target until verified on ARM.
.PHONY: campaign
campaign: angel_engine_campaign.3dsx
# Mirror the container headers for Windows IntelliSense only.
.PHONY: editor-headers
editor-headers: build/probe_shbin.h
	mkdir -p build-sdk/ctru build-sdk/portlibs build-sdk/newlib build-sdk/gcc build-sdk/fixed
	cp -Rn $(CTRULIB)/include/. build-sdk/ctru/
	cp -Rn $(PORTLIB)/include/. build-sdk/portlibs/
	cp -Rn $(DEVKITARM)/arm-none-eabi/include/. build-sdk/newlib/
	cp -Rn $(DEVKITARM)/lib/gcc/arm-none-eabi/16.1.0/include/. build-sdk/gcc/
	cp -Rn $(DEVKITARM)/lib/gcc/arm-none-eabi/16.1.0/include-fixed/. build-sdk/fixed/
build/campaign.o: campaign/main.cpp include/campaign.hpp include/campaign_scene.hpp include/probe.hpp include/profiler.hpp build/probe_shbin.h
	$(CXX) $(CXXFLAGS) -Ibuild -c $< -o $@
angel_engine_campaign.elf: build/campaign.o
	$(CXX) $(ARCH) -specs=3dsx.specs -Wl,--gc-sections,-Map,build/campaign.map -L$(CTRULIB)/lib $^ -lcitro2d -lcitro3d -lctru -lm -o $@
angel_engine_campaign.3dsx: angel_engine_campaign.elf
	3dsxtool $< $@
