FLAGS := -Wall -Wextra -g -fsanitize=address,undefined

.SECONDEXPANSION:

# home/nome.c -> bin/nome
bin/%: home/%.c
	@mkdir -p bin
	gcc -std=c17 $(FLAGS) $< -o $@ -lm

bin/%: home/%.cpp
	@mkdir -p bin
	g++ -std=c++20 $(FLAGS) $< -o $@ -lm

# home/nome/ -> bin/nome, linkando todos os .c de dentro (inclusive src/)
bin/%: $$(shell find home/$$* -name '*.c' 2>/dev/null)
	@mkdir -p bin
	gcc -std=c17 $(FLAGS) $^ -o $@ -lm

run: bin/$(F)
	@./bin/$(F)

clean:
	rm -rf bin

.PHONY: run clean
