build:
	g++ lfa.cpp -o lfa

run:
	./lfa

.PHONY: clean

clean:
	rm -f lfa