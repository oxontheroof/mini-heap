
DEPS = miniheap.hh

example: example.cc
	g++ -o build/example example.cc miniheap.hh

