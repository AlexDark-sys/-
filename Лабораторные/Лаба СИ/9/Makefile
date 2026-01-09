all: ./build/ ./main.o
	gcc ./build/main.o -o main.out

./build/:
	mkdir ./build/

main.o: ./main.c
	gcc ./main.c -c -o ./build/main.o

clean:
	rm -r ./build/ && rm ./main.out