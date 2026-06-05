.PHONY: configure build run clean

PRESET ?= debug

configure:
	cmake --preset $(PRESET)

build:
	cmake --build --preset $(PRESET)

run: build
	./build/$(PRESET)/physics

clean:
	rm -rf build
