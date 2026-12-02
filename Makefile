scheduler: scheduler.c
	gcc -Wall -o scheduler scheduler.c

clean:
	rm -f scheduler
