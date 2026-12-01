#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Artikl* PozicijaA;

typedef struct Artikl {
	char naziv[50];
	int kolicina;
	double cijena;
	PozicijaA next;
}artikl;

typedef struct Racun* PozicijaR;

typedef struct Racun {
	char datum[11];
	artikl artikli;
	PozicijaR next;
}racun;

int CitajRacune(char*, PozicijaR);
int UnosSortA(PozicijaA, PozicijaA);
int SortUnosR(PozicijaR, PozicijaR);
int Upit(PozicijaR, char*, char*, char*);

int main() {
	racun head = { .datum = {0}, .artikli = {0}, .next = NULL };
	char trazeni[50], od[11], doDatuma[11];

	PozicijaR tempR;
	PozicijaA tempA;

	if (CitajRacune("racuni.txt", &head) != 0)
		return -1;

	printf("Unesite naziv artikla:\n");
	if (scanf(" %49[^\n]", trazeni) != 1)
		printf("Greska pri unosu podataka.");

	printf("Unesite pocetni datum (YYYY-MM-DD):\n");
	if (scanf("%10s", od) != 1)
		printf("Greska pri unosu podataka.");

	printf("Unesite zavrsni datum (YYYY-MM-DD):\n");
	if (scanf("%10s", doDatuma) != 1)
		printf("Greska pri unosu podataka.");

	Upit(head.next, trazeni, od, doDatuma);

	while (head.next != NULL) {
		tempR = head.next;

		while (tempR->artikli.next != NULL) {
			tempA = tempR->artikli.next;
			tempR->artikli.next = tempA->next;
			free(tempA);
		}

		head.next = tempR->next;
		free(tempR);
	}

	return 0;
}

int CitajRacune(char* imeDat, PozicijaR P) {
	FILE* fp = NULL;
	FILE* f = NULL;
	PozicijaR R;
	PozicijaA A;
	char ime[100], naziv[50];
	int kolicina;
	double cijena;

	fp = fopen(imeDat, "r");
	if (fp == NULL) {
		printf("Greska pri otvaranju datoteke.");
		return -1;
	}

	while (fscanf(fp, " %99s", ime) == 1) {
		f = fopen(ime, "r");
		if (f == NULL) {
			printf("Greska pri otvaranju datoteke %s.\n", ime);
			continue;
		}

		R = (PozicijaR)malloc(sizeof(racun));
		if (R == NULL) {
			printf("Greska pri alociranju memorije.");
			fclose(f);
			fclose(fp);
			return -1;
		}

		R->artikli.next = NULL;
		R->next = NULL;

		if (fscanf(f, "%10s", R->datum) != 1) {
			printf("Greska pri citanju datuma.\n");
			free(R);
			fclose(f);
			continue;
		}

		while (fscanf(f, " %49[^,], %d, %lf", naziv, &kolicina, &cijena) == 3) {
			A = (PozicijaA)malloc(sizeof(artikl));
			if (A == NULL) {
				printf("Greska pri alociranju memorije.");
				fclose(f);
				fclose(fp);
				return -1;
			}
			strcpy(A->naziv, naziv);
			A->kolicina = kolicina;
			A->cijena = cijena;

			UnosSortA(&R->artikli, A);
		}
		fclose(f);
		SortUnosR(P, R);
	}

	fclose(fp);
	return 0;
}

int UnosSortA(PozicijaA P, PozicijaA Q) {

	while (P->next != NULL && strcmp(P->next->naziv, Q->naziv) < 0)
		P = P->next;

	Q->next = P->next;
	P->next = Q;

	return 0;
}

int SortUnosR(PozicijaR P, PozicijaR Q) {

	while (P->next != NULL && strcmp(P->next->datum, Q->datum) <= 0)
		P = P->next;

	Q->next = P->next;
	P->next = Q;

	return 0;
}

int Upit(PozicijaR P, char* naziv, char* od, char* doDatuma) {
	PozicijaA A;
	double ukupno = 0;
	int kolicina = 0;

	while (P != NULL) {

		if (strcmp(P->datum, od) >= 0 && strcmp(P->datum, doDatuma) <= 0) {
			A = P->artikli.next;
			while (A != NULL) {
				if (strcmp(A->naziv, naziv) == 0) {
					ukupno += A->kolicina * A->cijena;
					kolicina += A->kolicina;
				}
				A = A->next;
			}
		}
		P = P->next;
	}

	printf("\nArtikl '%s' od %s do %s: potroseno %.2f, kupljena kolicina %d\n",
		naziv, od, doDatuma, ukupno, kolicina);

	return 0;
}

	
