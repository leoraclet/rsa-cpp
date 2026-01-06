.PHONY:
all:
	cmake -S . -B ./build -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
	cmake --build build/
	./build/rsa_cpp

.PHONY:
b:
	cmake -S . -B ./build -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
	cmake --build build/

.PHONY:
r:
	./build/rsa_cpp

.PHONY:
clean:
	cmake --build ./build --target clean
	rm -rf ./build
