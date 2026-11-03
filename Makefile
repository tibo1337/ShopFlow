CC = gcc
CFLAGS = -std=c99 -Wall -Wextra
OBJ = menu.o utils.o produit.o client.o commande.o statistique.o initialisation.o

all: shopflow

shopflow: $(OBJ)
	$(CC) $(CFLAGS) -o shopflow $(OBJ)

%.o: %.c
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o shopflow shopflow.exe
