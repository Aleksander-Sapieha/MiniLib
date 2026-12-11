install:
	@mkdir -p /usr/local/include/mini
	
	@cp include/mini/*.hpp /usr/local/include/mini

test:
	@mkdir -p build
	@$(CXX) -std=c++26 -O2 -Wall -Wextra -Werror -ffreestanding -fno-exceptions -fno-rtti -fno-stack-protector -fPIE -fno-builtin -mno-red-zone -Iinclude src/test.cpp -o build/test
	@./build/test