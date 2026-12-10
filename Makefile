myshell: src/*.c
	gcc -Wall -Wextra -g -o myshell src/*.c

run: myshell
	./myshell

clean:
	rm -f myshell
