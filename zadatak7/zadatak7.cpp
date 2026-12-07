#define _CRT_SECURE_NO_WARNINGS 
#include <stdio.h>  
#include <stdlib.h> 
#include <string.h> 

// Definicija cvora hijerarhijske strukture (stabla) direktorija realizirane preko vezanih listi
typedef struct directory {
	char name[50];               // naziv direktorija ili pod-direktorija
	struct directory* parent;    // pokazivac na nadredeni (roditeljski) direktorij
	struct directory* children;  // pokazivac na prvi element vezane liste pod-direktorija
	struct directory* next;      // pokazivac na sljedeci direktorij na istoj dubini stabla
	int subdirectory_count;      // polje za broj pod-direktorija (trenutno se ne azurira u funkcijama)
} directory;

// Funkcija za kreiranje novog cvora direktorija na heapu
directory* newdirectory(char name[50], directory* parent) {
	// Rezervacija memorije velicine jedne strukture directory
	directory* newdir = malloc(sizeof(directory));
	if (newdir == NULL) {
		return 0; // prekid i povratak nule ako operacijski sustav ne moze dodijeliti memoriju
	}

	// Postavljanje osnovnih atributa i inicijalizacija pokazivaca na NULL
	strcpy(newdir->name, name);
	newdir->parent = parent;
	newdir->children = NULL; // novi direktorij inicijalno nema pod-direktorija
	newdir->next = NULL;     // jos nije povezan sa susjednim direktorijima na istoj razini

	return newdir; // vraca adresu novoformiranog direktorija
}

int main() {
	// Inicijalizacija pocetnog korijenskog direktorija i postavljanje trenutne lokacije na njega
	directory* root = newdirectory("ROOT", NULL);
	directory* curr = root; // pokazivac koji prati gdje se korisnik trenutno nalazi u stablu
	directory* p, * new;    // p sluzi za iteraciju kroz vezanu listu, a new za novi cvor

	int choice;     // odabrana opcija iz izbornika
	char name[50];  // pomocni spremnik za unos imena direktorija s tipkovnice

	// Glavna petlja programa koja radi dok korisnik ne odabere opciju 5 (izlaz)
	do {
		// Prikaz lokacije u kojoj se korisnik trenutno nalazi i dostupnih DOS-like naredbi
		printf("trenutni direktorij: %s\n", curr->name);
		printf("1-md\n"); // kreiranje novog pod-direktorija unutar trenutnog
		printf("2-cd dir\n"); // pozicioniranje unutar postojeceg pod-direktorija
		printf("3-cd..\n"); // povratak jednu razinu gore prema roditelju
		printf("4-dir\n"); // pregled pod-direktorija unutar trenutnog direktorija
		printf("5-izlaz\n"); // prekid rada petlje i izlaz iz programa
		scanf("%d", &choice);

		// Granjanje prema odabranoj naredbi korisnika
		switch (choice) {
		case 1:
			// Ucitavanje naziva novog direktorija i umetanje na pocetak liste djece trenutnog cvora
			printf("unesi ime novog dir:");
			scanf("%s", name);
			new = newdirectory(name, curr);
			new->next = curr->children; // novi cvor pokazuje na dosadasnji prvi pod-direktorij
			curr->children = new;       // novi cvor postaje novi pocetak liste pod-direktorija
			break;

		case 2:
			// Pretrazivanje vezane liste pod-direktorija trenutnog direktorija po imenu
			printf("unesi ime dir: ");
			scanf("%49s", name); // ogranicava unos na 49 znakova da se izbjegne prelijevanje polja name[50]
			p = curr->children;
			while (p != NULL && strcmp(p->name, name) != 0) {
				p = p->next; // pomak na sljedeci pod-direktorij dok se ne nade podudaranje ili kraj liste
			}

			// Ako je trazeni pod-direktorij pronaden, mijenja se trenutni direktorij
			if (p != NULL) {
				curr = p;
			}
			else printf("direktorij ne postoji\n");
			break;

		case 3:
			// Pomak na roditeljski cvor ako trenutni direktorij uopce ima roditelja
			if (curr->parent != NULL) {
				curr = curr->parent;
			}
			else printf("vec si u root direktoriju\n"); // ROOT nema roditelja (parent == NULL)
			break;

		case 4:
			// Ispis svih naziva pod-direktorija povezanih u listu children trenutnog direktorija
			p = curr->children;
			if (p == NULL) printf("dir je prazan\n"); // poruka kada nema nijednog pod-direktorija
			while (p != NULL) {
				printf("%s\n", p->name);
				p = p->next;
			}
			break;

		case 5:
			// Potvrda izlaska iz programa
			printf("izlaz iz programa\n");
			break;

		default:
			// Rukovanje slucajem kada korisnik unese broj izvan raspona 1-5
			printf("neispravan unos\n");
			break;
		}
	} while (choice != 5);

	return 0; 
}