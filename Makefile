FLAGS := -Wall -Wextra -g -fsanitize=address,undefined

FONTES_C   := $(shell find home -name '*.c' 2>/dev/null)
FONTES_CPP := $(shell find home -name '*.cpp' 2>/dev/null)

vpath %.c   $(sort $(dir $(FONTES_C)))
vpath %.cpp $(sort $(dir $(FONTES_CPP)))

BIN := $(addprefix bin/,$(basename $(notdir $(FONTES_C)) $(notdir $(FONTES_CPP))))

all: $(BIN)
	@test -n "$(BIN)" || echo "Nenhum .c/.cpp em home/ ainda."

bin/%: %.c
	@mkdir -p bin
	gcc -std=c17 $(FLAGS) $< -o $@ -lm

bin/%: %.cpp
	@mkdir -p bin
	g++ -std=c++20 $(FLAGS) $< -o $@ -lm

run: bin/$(F)
	@./bin/$(F)

clean:
	rm -rf bin

.PHONY: all run clean
