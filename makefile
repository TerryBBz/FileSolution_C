Ecole.exe: main.c ecole.c classe.o eleve.o date.o
	gcc main.c ecole.c classe.o eleve.o date.o -o Ecole.exe

classe.o: classe.c eleve.o date.o 
	gcc -c classe.c

eleve.o: eleve.c date.o	
	gcc -c eleve.c

date.o: date.c
	gcc -c date.c

MrProper:
	@echo « Nettoyage des fichiers .o » 
	@rm -f *.o