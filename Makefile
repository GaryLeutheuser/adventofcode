# Advent of Code build helper.
#
#   make new D=2026/day01           create the day from template/main.cc
#   make run D=2026/day01           build, then run on 2026/day01/input.txt
#   make run D=2026/day01 IN=ex.txt run on another file in that day's dir
#   make clean                      remove build/
#
# Sanitizers (address + undefined) are on by default; SAN=0 turns them off.
# On Fedora they need: sudo dnf install libasan libubsan
#
# Each day is a single main.cc that reads its input from stdin.

CXX      ?= g++
SAN      ?= 1
CXXFLAGS ?= -std=c++23 -Wall -Wextra -g -O1
ifeq ($(SAN),1)
  CXXFLAGS += -fsanitize=address,undefined
endif
IN       ?= input.txt

BIN := build/$(D)/main

.PHONY: run new clean check-d check-src

check-d:
	@test -n "$(D)" || { echo "usage: make run D=YYYY/dayNN [IN=file]"; exit 1; }

check-src: check-d
	@test -f $(D)/main.cc || { echo "no $(D)/main.cc - try: make new D=$(D)"; exit 1; }

build/%/main: %/main.cc
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $< -o $@

run: check-src $(BIN)
	@test -f $(D)/$(IN) || { echo "no $(D)/$(IN) - save your input there"; exit 1; }
	@./$(BIN) < $(D)/$(IN)

new: check-d
	@test ! -e $(D)/main.cc || { echo "$(D)/main.cc already exists"; exit 1; }
	@mkdir -p $(D)
	@cp template/main.cc $(D)/main.cc
	@echo "created $(D)/main.cc - put your input in $(D)/input.txt"

clean:
	rm -rf build
