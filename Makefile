
hi:
	echo "hi"

%: %.cpp
	g++ $@.cpp -std=c++23 -o $@


