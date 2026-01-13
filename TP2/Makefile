# LIFAP6 - Automne 2017 - R. Chaine

# Pour compiler utiliser simplement la commande make (ou make main.ex)
# Pour compiler la version r�cursive utiliser la commande make main_rec.ex


main.ex : main.o liste.o element.o
# L'executable main.ex doit �tre remis � jour si certains des fichiers 
# main.o liste.o et element.o sont plus r�cents
	g++ main.o liste.o element.o -omain.ex

main_rec.ex : main.o liste_rec.o  element.o
# L'executable main_rec.ex doit �tre remis � jour si certains des fichiers 

# main.o liste_rec.o et element.o sont plus r�cents
	g++ main.o liste_rec.o element.o -omain_rec.ex

element.o : element.cpp element.h
# Le fichier objet element.o doit �tre remis � jour si certains des fichiers
#  element.cpp et element.h sont plus r�cents
	g++ -Wall -c element.cpp

liste.o : liste.cpp liste.h element.h
# Le fichier objet liste.o doit �tre remis � jour si certains des fichiers
# liste.cpp liste.h et element.h sont plus r�cents
	g++ -Wall -c liste.cpp 

liste_rec.o : liste.cpp liste.h element.h
# Le fichier objet liste_rec.o doit �tre remis � jour si certains des fichiers
# liste.cpp liste.h et element.h sont plus r�cents
	g++ -D_RECURSIF -Wall -c liste.cpp -oliste_rec.o

main.o : main.cpp liste.h element.h
# Le fichier objet main.o doit �tre remis � jour si certains des fichiers
# main.cpp liste.h et element.h sont plus r�cents
	g++ -Wall -ansi -c main.cpp

clean :
	-rm *.o *~

veryclean : clean 
	-rm *.ex

