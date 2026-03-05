inverted.exe : main.o create_database.o display_database.o my_func.o save_database.o search_database.o update_database.o
	gcc -o inverted.exe main.o create_database.o display_database.o my_func.o save_database.o search_database.o update_database.o

main.o : main.c inverted_search.h
	gcc -c main.c

create_database.o : create_database.c inverted_search.h
	gcc -c create_database.c

display_database.o : display_database.c inverted_search.h
	gcc -c display_database.c

my_func.o : my_func.c inverted_search.h
	gcc -c my_func.c

save_database.o : save_database.c inverted_search.h
	gcc -c save_database.c

search_database.o : search_database.c inverted_search.h
	gcc -c search_database.c

update_database.o : update_database.c inverted_search.h
	gcc -c update_database.c


clean :
	rm *.exe *.o