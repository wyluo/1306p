default: beco-sim.a

# Override enviroment (don't use ccache, use local verilator files)
override VERILATOR_ROOT=./verilator
override OBJCACHE=

beco-sim_sources: beco-sim_sources.tar.gz
	tar -C $(<D) -xzf $<

beco-sim.a: beco-sim_sources
	$(MAKE) -j 4 -f Makefile_obj $@ VERILATOR_ROOT=./verilator OBJCACHE=

clean rel:
	$(MAKE) -j 4 -f Makefile_obj $@ VERILATOR_ROOT=./verilator

distclean: clean
	rm -f *.cpp *.h *.mk

