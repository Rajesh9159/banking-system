
out:main.o input.o accounts.o display.o transaction.o storage.o
	gcc main.o input.o accounts.o display.o transaction.o storage.o -o out

main.o:main.c
	gcc -c main.c

input.o:input.c
	gcc -c input.c

accounts.o:accounts.c
	gcc -c accounts.c

display.o:display.c
	gcc -c display.c

transaction.o:transaction.c
	gcc -c transaction.c

storage.o:storage.c
	gcc -c storage.c

clean:
	rm -f *.o out

