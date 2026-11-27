target = calc
src = $(wildcard ./*.cpp)
obj = $(patsubst %.cpp, %.o, $(src))
$(target) : $(obj) 
	g++ $(obj) -o $(target) -I ./include
%.o : %.cpp
	g++ -c $< -I ./include
.PHONY: clean
clean :
#	-mkdir /abc
	rm $(obj) $(target)
